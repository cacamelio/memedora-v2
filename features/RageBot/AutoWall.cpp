#include "AutoWall.h"
#include "../../SDK/Interfaces.h"
#include "../../SDK/Misc/CBasePlayer.h"
#include "../../Utils/Utils.h"
#include "../../SDK/Globals.h"

inline bool CGameTrace::DidHitWorld() const
{
	return hit_entity->EntIndex() == 0;
}
inline bool CGameTrace::DidHitNonWorldEntity() const
{
	return hit_entity != NULL && !DidHitWorld();
}

bool CAutoWall::is_breakable_entity(CBaseEntity* e)
{
	if (!e || !e->EntIndex())
		return false;

	auto pClass = e->GetClientClass();

	if (!pClass)
	{
		return false;
	}

	if (pClass == nullptr)
	{
		return false;
	}

	return pClass->m_ClassID == 30 || pClass->m_ClassID == 31;
}


inline void TraceLine(const Vector& absStart, const Vector& absEnd, unsigned int mask, void* ignore, CGameTrace* ptr)
{
	Ray_t ray;
	ray.Init(absStart, absEnd);
	CTraceFilter filter;
	filter.pSkip = ignore;

	EngineTrace->TraceRay(ray, mask, &filter, ptr);
}

void CAutoWall::ClipTraceToPlayers(const Vector& start, const Vector& end, const unsigned int mask, ITraceFilter* filter, CGameTrace* trace, CBasePlayer* target = nullptr) {
	/*static void* UTIL_ClipTraceToPlayers = Utils::PatternScan("client.dll", "53 8B DC 83 EC 08 83 E4 F0 83 C4 04 55 8B 6B 04 89 6C 24 04 8B EC 81 EC ? ? ? ? 0F 57 C9");

	_asm
	{
		MOV		EAX, filter
		LEA		ECX, trace
		PUSH	ECX
		PUSH	EAX
		PUSH	mask
		LEA		EDX, start
		LEA		ECX, end
		CALL	UTIL_ClipTraceToPlayers
		ADD		ESP, 0xC
	}*/

	CGameTrace playerTrace;
	Ray_t ray(start, end);

	if (target) {
		if (!EngineTrace->ClipRayToPlayer(ray, mask, target, &playerTrace))
			return;

		if (playerTrace.fraction < trace->fraction)
			*trace = playerTrace;

		return;
	}

	float minFraction = trace->fraction;
	for (int i = 0; i < ClientState->m_nMaxClients; ++i) {
		CBasePlayer* pl = reinterpret_cast<CBasePlayer*>(EntityList->GetClientEntity(i));

		if (!pl || !pl->IsAlive() || pl->m_bDormant())
			continue;

		if (filter && !filter->ShouldHitEntity((IHandleEntity*)pl, mask))
			continue;

		const Vector mins = pl->m_vecMins();
		const Vector maxs = pl->m_vecMaxs();

		const Vector center = pl->m_vecOrigin() + (maxs + mins) * 0.5f;

		if (EngineTrace->DistanceToRay(start, end, center) > 60.f)
			continue;

		if (!EngineTrace->ClipRayToPlayer(ray, mask, pl, &playerTrace))
			continue;

		if (playerTrace.fraction < minFraction) {
			*trace = playerTrace;
			minFraction = playerTrace.fraction;
		}
	}

}

bool CAutoWall::TraceToExit(CGameTrace& enterTrace, CGameTrace& exitTrace, const Vector& startPosition, const Vector& direction, int enterMaterial)
{
	Vector start;
	float currentDistance = 0;
	int firstContents = 0;

	float maxDistance = 80.f;
	float rayExtension = 4.f;

	// heavy optimization
	switch (enterMaterial) {
	case CHAR_TEX_PLASTER:
		maxDistance = 50.f;
		rayExtension = 6.f;
		break;
	case CHAR_TEX_ROCK:
	case CHAR_TEX_CONCRETE:
		maxDistance = 40.f;
		rayExtension = 6.f;
		break;
	case CHAR_TEX_METAL:
		maxDistance = 30.f;
		break;
	}

	CTraceFilter filter;
	Ray_t ray;

	while (currentDistance <= maxDistance)
	{
		currentDistance += rayExtension;

		start = startPosition + direction * currentDistance;

		int pointContents = EngineTrace->GetPointContents_WorldOnly(start, MASK_SHOT_HULL | CONTENTS_HITBOX);

		if (!firstContents)
			firstContents = pointContents;

		if (pointContents & MASK_SHOT_HULL && (!(pointContents & CONTENTS_HITBOX) || pointContents == firstContents))
			continue;

		ray.Init(start, start - (direction * rayExtension));
		filter.pSkip = nullptr;

		EngineTrace->TraceRay(ray, MASK_SHOT_HULL | CONTENTS_HITBOX, &filter, &exitTrace);

		if (exitTrace.startsolid && exitTrace.surface.flags & SURF_HITBOX)
		{
			ray.Init(start, startPosition);
			filter.pSkip = exitTrace.hit_entity;

			EngineTrace->TraceRay(ray, MASK_SHOT_HULL, &filter, &exitTrace);

			if (exitTrace.DidHit() && !exitTrace.startsolid)
			{
				start = exitTrace.endpos;
				return true;
			}
			continue;
		}

		if (exitTrace.DidHit() && !exitTrace.startsolid)
		{
			if (is_breakable_entity(enterTrace.hit_entity) && is_breakable_entity(exitTrace.hit_entity))
				return true;

			if (enterTrace.surface.flags & SURF_NODRAW || !(exitTrace.surface.flags & SURF_NODRAW) && (exitTrace.plane.normal.Dot(direction) <= 1.f))
			{
				float multAmount = exitTrace.fraction * 4.f;
				start -= direction * multAmount;
				return true;
			}

			continue;
		}

		if (!exitTrace.DidHit() || exitTrace.startsolid) {
			if (enterTrace.DidHitNonWorldEntity() && is_breakable_entity(enterTrace.hit_entity)) {
				exitTrace = enterTrace;
				exitTrace.endpos = start + direction;
				return true;
			}

			continue;
		}
	}
	return false;
}

bool CAutoWall::HandleBulletPenetration(CBasePlayer* attacker, CCSWeaponData* weaponData, CGameTrace& enterTrace, surfacedata_t* enterSurfaceData, Vector& eyePosition, Vector direction, int& possibleHitsRemaining, float& currentDamage, float penetrationPower)
{
	static auto ff_damage_reduction_bullets = CVar->FindVar("ff_damage_reduction_bullets")->GetFloat();
	static auto ff_damage_bullet_penetration = CVar->FindVar("ff_damage_bullet_penetration")->GetFloat();

	if (possibleHitsRemaining <= 0 || weaponData->flPenetration <= 0 || currentDamage < 1) {
		//possibleHitsRemaining = 0;
		return false;
	}

	//SafeLocalPlayer() false;
	CGameTrace exitTrace;
	auto* pEnemy = (CBasePlayer*)enterTrace.hit_entity;

	const int enter_material = enterSurfaceData->game.material;

	if (!enterSurfaceData || enterSurfaceData->game.flPenetrationModifier <= 0)
		return false;

	const auto enter_penetration_modifier = enterSurfaceData->game.flPenetrationModifier;
	//float enterDamageModifier = enterSurfaceData->game.damagemodifier;// , modifier, finalDamageModifier, combinedPenetrationModifier;
	const bool isSolidSurf = (enterTrace.contents & CONTENTS_GRATE);
	const bool isLightSurf = (enterTrace.surface.flags & SURF_NODRAW);

	if ((possibleHitsRemaining <= 0 && !isLightSurf && !isSolidSurf && enter_material != CHAR_TEX_GRATE && enter_material != CHAR_TEX_GLASS)
		|| penetrationPower <= 0)
		return false;

	Vector end;
	int enterMaterial = enterSurfaceData->game.material;
	if (!TraceToExit(enterTrace, exitTrace, enterTrace.endpos, direction, enterMaterial)) {
		if (!(EngineTrace->GetPointContents(enterTrace.endpos, 0x600400B) & 0x600400B))
			return false;
	}

	auto* const exitSurfaceData = PhysicSurfaceProps->GetSurfaceData(exitTrace.surface.surfaceProps);
	const int exitMaterial = exitSurfaceData->game.material;
	const float exitSurfPenetrationModifier = exitSurfaceData->game.flPenetrationModifier;
	//float exitDamageModifier = exitSurfaceData->game.damagemodifier;

	float combined_damage_modifier = 0.16f;
	float combined_penetration_modifier;

	//Are we using the newer penetration system?
	if (enter_material == CHAR_TEX_GLASS || enter_material == CHAR_TEX_GRATE) {
		combined_damage_modifier = 0.05f;
		combined_penetration_modifier = 3;
	}
	else if (isSolidSurf || isLightSurf) {
		combined_damage_modifier = 0.16f;
		combined_penetration_modifier = 1;
	}
	else if (enter_material == CHAR_TEX_FLESH && !ff_damage_reduction_bullets && pEnemy != nullptr && pEnemy->IsPlayer() && pEnemy->m_iTeamNum() == Cheat.LocalPlayer->m_iTeamNum())
	{
		if (ff_damage_bullet_penetration == 0)
		{
			// don't allow penetrating players when FF is off
			combined_penetration_modifier = 0;
			return false;
		}

		combined_penetration_modifier = ff_damage_bullet_penetration;
	}
	else {
		combined_penetration_modifier = (enter_penetration_modifier + exitSurfPenetrationModifier) / 2;
	}

	if (enter_material == exitMaterial) {
		if (exitMaterial == CHAR_TEX_WOOD || exitMaterial == CHAR_TEX_CARDBOARD)
			combined_penetration_modifier = 3;
		else if (exitMaterial == CHAR_TEX_PLASTIC)
			combined_penetration_modifier = 2;
	}

	auto penetration_mod = fmaxf(0.f, (3.f / penetrationPower) * 1.25f);

	float modifier = fmaxf(0, 1.0f / combined_penetration_modifier);

	auto thickness = (exitTrace.endpos - enterTrace.endpos).Length();

	const auto lost_damage = ((modifier * 3.f) * penetration_mod + (currentDamage * combined_damage_modifier)) + (((thickness * thickness) * modifier) / 24.f);

	currentDamage -= std::fmaxf(0.f, lost_damage);

	if (currentDamage < 1.f)
		return false;

	eyePosition = exitTrace.endpos;
	--possibleHitsRemaining;

	return true;
}

bool CAutoWall::FireBullet(CBasePlayer* attacker, const Vector& start, const Vector& end, FireBulletData_t& data, CBasePlayer* target) {
	static ConVar* mp_friendlyfire = CVar->FindVar("mp_friendlyfire");

	Vector eyePosition = start;
	Vector direction = (end - start).Q_Normalized();

	if (!ctx.weapon_info)
		return false;

	CTraceFilter filter;
	filter.pSkip = attacker;

	float currentDistance = 0.f;
	float maxRange = ctx.weapon_info->flRange;
	float targetRange = (end - start).LengthSqr();

	int possibleHitsRemaining = 4;
	data.damage = ctx.weapon_info->iDamage;
	auto penetrationPower = ctx.weapon_info->flPenetration;
	Ray_t ray;

	while (possibleHitsRemaining > 0 && data.damage >= 1.f) {
		maxRange -= currentDistance;

		Vector end = eyePosition + direction * maxRange;

		ray.Init(eyePosition, end);
		EngineTrace->TraceRay(ray, MASK_SHOT_HULL | CONTENTS_HITBOX, &filter, &data.enterTrace);

		ClipTraceToPlayers(eyePosition, end + direction * 40.f, MASK_SHOT_HULL | CONTENTS_HITBOX, &filter, &data.enterTrace, target);

		data.impacts[data.num_impacts++] = data.enterTrace.endpos;

		if (data.enterTrace.fraction == 1.f)
			return !target;

		surfacedata_t* enterSurfaceData = PhysicSurfaceProps->GetSurfaceData(data.enterTrace.surface.surfaceProps);
		const float enterSurfPenetrationModifier = enterSurfaceData->game.flPenetrationModifier;


		currentDistance += data.enterTrace.fraction * maxRange;

		data.damage *= std::powf(ctx.weapon_info->flRangeModifier, (currentDistance * 0.002f));

		if (target == nullptr && ((currentDistance * currentDistance) > targetRange))
			return true;

		if (currentDistance > 3000.f || enterSurfPenetrationModifier < 0.1f)
			break;

		CBasePlayer* hit_player = reinterpret_cast<CBasePlayer*>(data.enterTrace.hit_entity);

		if (hit_player && hit_player->m_iTeamNum() == attacker->m_iTeamNum())
			return false;

		if (data.enterTrace.hit_entity && data.enterTrace.hit_entity->IsPlayer() && (!target || target == data.enterTrace.hit_entity))
		{
			hit_player->ScaleDamage(data.enterTrace.hitgroup, ctx.weapon_info, data.damage);
			return true;
		}

		if (!HandleBulletPenetration(attacker, ctx.weapon_info, data.enterTrace, enterSurfaceData, eyePosition, direction, possibleHitsRemaining, data.damage, penetrationPower))
			break;
	}

	return false;
}

CAutoWall* AutoWall = new CAutoWall;