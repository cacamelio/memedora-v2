#include "ESP.h"

#include <vector>
#include <string>
#include <algorithm>

#include "../../SDK/NetMessages.h"
#include "../../SDK/Globals.h"
#include "../../SDK/Misc/CBaseCombatWeapon.h"
#include "../../Utils/Utils.h"
#include "GrenadePrediction.h"
#include "../RageBot/LagCompensation.h"
#include "../RageBot/AnimationSystem.h"
#include "WeaponIcons.h"
#include "../../Utils/Console.h"
#include "../../ImGui/imgui_settings.h"

CWorldESP* WorldESP = new CWorldESP;


void CWorldESP::Draw() {
	Menu->draw_watermark();
	if (!config.visuals.esp.enable->get() || !Cheat.InGame || !Cheat.LocalPlayer) return;

	for (int i = 0; i < ClientState->m_nMaxClients; i++) {
		UpdatePlayer(i);
		DrawPlayer(i);
	}
}


void ProcessSharedESP(const SharedVoiceData_t* data) {
	SharedESP_t esp = *(SharedESP_t*)data;

	int ent_index = EngineClient->GetPlayerForUserID(esp.m_iPlayer);
	auto& esp_info = WorldESP->GetESPInfo(ent_index);

	CBasePlayer* player = reinterpret_cast<CBasePlayer*>(EntityList->GetClientEntity(ent_index));

	if (!player || player == Cheat.LocalPlayer || !player->m_bDormant())
		return;

	esp_info.m_iActiveWeapon = esp.m_ActiveWeapon;
	esp_info.m_flLastUpdateTime = GlobalVars->curtime;
	esp_info.m_nHealth = esp.m_iHealth;
	esp_info.m_bValid = true;
	player->m_vecOrigin() = Vector(esp.m_vecOrigin.x, esp.m_vecOrigin.y, esp.m_vecOrigin.z);
	player->m_iHealth() = esp.m_iHealth;

	esp_info.m_flLastSharedData = GlobalVars->realtime;
}

void ParseOtherShared(const VoiceDataOther* data) {
	auto fatal_data = reinterpret_cast<const SharedEsp_Fatality*>(data);

	if (fatal_data->identifier != 0x7FFA && fatal_data->identifier != 0x7FFB)
		return;

	if (fatal_data->server_tick == 0xDEADC0DE)
		return;

	int ent_index = EngineClient->GetPlayerForUserID(fatal_data->user_id);
	auto& esp_info = WorldESP->GetESPInfo(ent_index);
	const auto player = reinterpret_cast<CBasePlayer*>(EntityList->GetClientEntity(ent_index));

	if (!player || !player->m_bDormant() || !player->IsEnemy())
		return;

	player->m_vecOrigin() = fatal_data->pos;
	esp_info.m_iActiveWeapon = fatal_data->weapon_id + (fatal_data->identifier == 0x7FFB ? 400 : 0);
	esp_info.m_flLastUpdateTime = GlobalVars->curtime;
	esp_info.m_flLastSharedData = GlobalVars->realtime;
}

void CWorldESP::RegisterCallback() {
	NetMessages->AddArcticDataCallback(ProcessSharedESP);
	NetMessages->AddVoiceDataCallback(ParseOtherShared);
}

void CWorldESP::ProcessSound(const SoundInfo_t& sound) {
	if (!config.visuals.esp.dormant->get())
		return;

	if (sound.nEntityIndex == 0 || sound.vOrigin.Zero())
		return;

	CBaseEntity* sound_source = EntityList->GetClientEntity(sound.nEntityIndex);

	if (!sound_source)
		return;

	CBasePlayer* player = nullptr;
	CBasePlayer* moveparent = reinterpret_cast<CBasePlayer*>(EntityList->GetClientEntityFromHandle(sound_source->moveparent()));
	CBasePlayer* shadow_parent = reinterpret_cast<CBasePlayer*>(sound_source->GetShadowParent());
	CBasePlayer* owner = nullptr;

	if (sound_source->IsWeapon()) {
		owner = reinterpret_cast<CBasePlayer*>(EntityList->GetClientEntityFromHandle(reinterpret_cast<CBaseCombatWeapon*>(sound_source)->m_hOwner()));
		if (!owner)
			owner = reinterpret_cast<CBasePlayer*>(EntityList->GetClientEntityFromHandle(reinterpret_cast<CBaseCombatWeapon*>(sound_source)->m_hOwnerEntity()));
	}

	if (sound_source->IsPlayer())
		player = reinterpret_cast<CBasePlayer*>(sound_source);
	else if (moveparent && moveparent->IsPlayer())
		player = moveparent;
	else if (owner && owner->IsPlayer())
		player = owner;
	else if (shadow_parent && shadow_parent->IsPlayer())
		player = shadow_parent;
	else
		return;

	if (!player || !player->m_bDormant() || player->IsTeammate() || !player->IsAlive())
		return;

	auto& info = esp_info[player->EntIndex()];

	if (abs(GlobalVars->realtime - info.m_flLastSharedData) < 0.5f)
		return;

	Vector origin = sound.vOrigin;

	auto trace = EngineTrace->TraceHull(origin, origin - Vector(0, 0, 128), Vector(-16, -16, 0), Vector(16, 16, 72), MASK_SOLID, player);
	player->m_vecOrigin() = trace.fraction == 1.f ? trace.startpos : trace.endpos;

	info.m_flLastUpdateTime = GlobalVars->curtime;
	info.m_bValid = true;
}

void CWorldESP::AntiFatality() {
	SharedEsp_Fatality data;
	data.identifier = 0x7FFA;
	data.server_tick = 0xDEADC0DE;
	data.weapon_id = Ssg08;
	data.pos = Vector(12, 12, 13);

	for (int i = 0; i < GlobalVars->max_clients; i++) {
		CBasePlayer* pl = (CBasePlayer*)EntityList->GetClientEntity(i);
		if (!pl)
			continue;
		player_info_t info;
		EngineClient->GetPlayerInfo(i, &info);
		data.user_id = info.userId;
		NetMessages->SendDataRaw((VoiceDataOther*)&data);
	}
}

void CWorldESP::UpdatePlayer(int id) {
	CBasePlayer* player = (CBasePlayer*)EntityList->GetClientEntity(id);
	auto& info = esp_info[id];

	info.player = player;
	if (!player) {
		info.m_bValid = false;
		return;
	}

	if (player->m_iTeamNum() == 1) {
		info.m_bValid = false;
		info.m_nHealth = 0;

		if (player->m_iObserverMode() != OBS_MODE_IN_EYE && player->m_iObserverMode() != OBS_MODE_CHASE)
			return;

		CBasePlayer* spec_pl = reinterpret_cast<CBasePlayer*>(EntityList->GetClientEntityFromHandle(player->m_hObserverTarget()));
		if (!spec_pl)
			return;

		if (spec_pl->IsTeammate())
			return;

		ESPInfo_t& spec_info = esp_info[spec_pl->EntIndex()];
		spec_info.m_vecOrigin = player->GetAbsOrigin();
		spec_info.m_flLastUpdateTime = GlobalVars->curtime;
		return;
	}

	if (player->IsTeammate() || !player->IsAlive()) {
		info.m_flLastUpdateTime = GlobalVars->curtime - 12.f;
		info.m_bValid = false;
		return;
	}

	info.m_bDormant = player->m_bDormant();

	auto& records = LagCompensation->records(id);

	if (records.empty())
		info.m_bDormant = true;

	if (!info.m_bDormant)
		info.m_nHealth = player->m_iHealth();

	if (!info.m_bDormant) {
		LagRecord* latestRecord = &records.back();

		if (latestRecord->m_flDuckAmout > 0.01f && latestRecord->m_flDuckAmout < 0.9 && player->m_flDuckSpeed() == 8)
			info.m_nFakeDuckTicks++;
		else
			info.m_nFakeDuckTicks = 0;

		info.m_vecOrigin = AnimationSystem->GetInterpolated(player);
		info.m_bFakeDuck = info.m_nFakeDuckTicks > 14;
		info.m_bExploiting = latestRecord->shifting_tickbase;
		info.m_bBreakingLagComp = latestRecord->breaking_lag_comp;
	}
	else {
		if (info.m_nHealth == 0)
			info.m_bValid = false;

		info.m_nFakeDuckTicks = 0;
		info.m_bFakeDuck = false;
		info.m_bExploiting = false;
		info.m_bBreakingLagComp = false;

		if (config.misc.miscellaneous.gamesense_mode->get())
			info.m_vecOrigin = player->m_vecOrigin();
		else
			info.m_vecOrigin.Interpolate(player->m_vecOrigin(), GlobalVars->frametime * 32);
	}

	float playerHeight = player->m_vecMaxs().z;
	if (playerHeight == 0) {
		info.m_bValid = false;
		return;
	}

	Vector2 head = Render->WorldToScreen(info.m_vecOrigin + Vector(0, 0, playerHeight));
	Vector2 feet = Render->WorldToScreen(info.m_vecOrigin);

	if (!head.Invalid() && !feet.Invalid()) {
		if (head.y > feet.y)
			std::swap(head.y, feet.y);

		int h = feet.y - head.y;
		int w = h * 0.3f;

		int bboxCenter = (feet.x + head.x) * 0.5f;
		info.m_BoundingBox[0] = Vector2(head.x - w, head.y);
		info.m_BoundingBox[1] = Vector2(head.x + w, feet.y);

		info.m_bValid = info.m_BoundingBox[0].x > 0 && info.m_BoundingBox[0].y > 0 && info.m_BoundingBox[1].x < Cheat.ScreenSize.x && info.m_BoundingBox[1].y < Cheat.ScreenSize.y;
	}
	else {
		info.m_bValid = false;
	}

	if (info.m_bDormant) {
		float unupdatedTime = GlobalVars->curtime - info.m_flLastUpdateTime;

		if (unupdatedTime > 3)
			info.m_flAlpha = max((6 - unupdatedTime) * 0.33f, 0.f);
		else
			info.m_flAlpha = 1.f;

		if (unupdatedTime > 6)
			info.m_bValid = false;
	}
	else {
		info.m_flAlpha = 1.f;
		info.m_flLastUpdateTime = GlobalVars->curtime;

		if (config.visuals.other_esp.radar->get())
			player->m_bSpotted() = true;

		CBaseCombatWeapon* weapon = player->GetActiveWeapon();

		if (weapon)
			info.m_iActiveWeapon = weapon->m_iItemDefinitionIndex();
	}
}

/*
std::string GetRegistryValue(HKEY hKey, const std::string& subKey, const std::string& valueName)
{
	HKEY hSubKey;
	if (RegOpenKeyExA(hKey, subKey.c_str(), 0, KEY_READ, &hSubKey) != ERROR_SUCCESS)
	{
		return "";
	}

	DWORD valueType;
	DWORD dataSize;
	if (RegQueryValueExA(hSubKey, valueName.c_str(), nullptr, &valueType, nullptr, &dataSize) != ERROR_SUCCESS)
	{
		RegCloseKey(hSubKey);
		return "";
	}

	if (valueType != REG_SZ && valueType != REG_EXPAND_SZ)
	{
		RegCloseKey(hSubKey);
		return "";
	}

	std::string value(dataSize, '\0');
	if (RegQueryValueExA(hSubKey, valueName.c_str(), nullptr, nullptr, reinterpret_cast<LPBYTE>(&value[0]), &dataSize) != ERROR_SUCCESS)
	{
		RegCloseKey(hSubKey);
		return "";
	}

	RegCloseKey(hSubKey);

	// Remove null-terminating characters
	value.resize(dataSize - 1);

	return value;
}
*/

void CMenu::draw_watermark()
{
	// wooski youre a nigger -Mk
}

void CWorldESP::DrawPlayer(int id) {
	auto& info = esp_info[id];
	if (!info.m_bValid)
		return;

	CBasePlayer* player = info.player;

	if (info.m_bDormant && !config.visuals.esp.dormant->get())
		return;

	if (info.m_BoundingBox[0].Invalid() || info.m_BoundingBox[1].Invalid())
		return;

	DrawBox(info);
	DrawHealth(info);
	DrawAmmo(info, player);
	DrawName(info);
	DrawFlags(info);
	DrawWeapon(info);
	//SpinningStar(info);
}

struct Box {
	int x, y, w, h;
};


void CWorldESP::DrawBox(const ESPInfo_t& info) {
	if (!config.visuals.esp.options->get(0))
		return;

	Color clr = config.visuals.esp.box_color->get();
	if (info.m_bDormant)
		clr = config.visuals.esp.dormant_color->get();

	clr.a *= info.m_flAlpha;


	Render->Box(info.m_BoundingBox[0], info.m_BoundingBox[1], clr);
	Render->Box(info.m_BoundingBox[0] - Vector2(1, 1), info.m_BoundingBox[1] + Vector2(1, 1), Color(0, 0, 0, 150 * clr.a / 255));
	Render->Box(info.m_BoundingBox[0] + Vector2(1, 1), info.m_BoundingBox[1] - Vector2(1, 1), Color(0, 0, 0, 150 * clr.a / 255));
}



/*

if( g_Vars.esp.draw_ammo_bar ) {
		auto animLayer = player->m_AnimOverlay( ).Element( 1 );
		if( animLayer.m_pOwner && pWeaponData->m_iWeaponType != WEAPONTYPE_GRENADE && pWeaponData->m_iWeaponType != WEAPONTYPE_KNIFE && pWeaponData->m_iWeaponType != WEAPONTYPE_C4 ) {
			index += 6;

			auto activity = player->GetSequenceActivity( animLayer.m_nSequence );

			int current = pWeapon->m_iClip1( );
			int max = pWeaponData->m_iMaxClip;
			bool reloading = activity == 967 && animLayer.m_flWeight != 0.f;
			int reload_percentage = reloading ? std::ceil( 100 * animLayer.m_flCycle ) : 100;
			float scale;

			// check for reload.
			if( reloading )
				scale = animLayer.m_flCycle;

			// not reloading.
			// make the division of 2 ints produce a float instead of another int.
			else
				scale = max != -1 ? ( float )current / max : 1.f;

			// relative to bar.
			int bar = ( int )std::round( ( bbox.w - 2 ) * scale );

			// draw.
			Render::Engine::RectFilled( bbox.x, bbox.y + bbox.h + 2, bbox.w, 4, Color( 0, 0, 0, 180 * this->m_flAlpha[ player->EntIndex( ) ] ) );

			Color clr = g_Vars.esp.ammo_color.ToRegularColor( );
			clr.RGBA[ 3 ] *= this->m_flAlpha[ player->EntIndex( ) ];

			Render::Engine::Rect( bbox.x + 1, bbox.y + bbox.h + 3, bar, 2, clr );

			// less then a 5th of the bullets left.
			if( current < max || reloading ) {
				Render::Engine::pixel_reg.string( bbox.x + bar, bbox.y + bbox.h, Color( 255, 255, 255, 180 * this->m_flAlpha[ player->EntIndex( ) ] ), std::to_string( reloading ? reload_percentage : current ).append( reloading ? XorStr( "%" ) : XorStr( "" ) ), Render::Engine::ALIGN_CENTER );
			}
		}
	}
*/

void CWorldESP::DrawAmmo(const ESPInfo_t& info, CBasePlayer* player) {
	if (!config.visuals.esp.options->get(3))
		return;

	Color clr(0, 255, 0);

	auto weapon = player->GetActiveWeapon();
	CCSWeaponData* weapon_info = nullptr;

	if (weapon)
		weapon_info = weapon->GetWeaponInfo();

	if (!weapon_info)
		return;

	auto ammo = weapon->m_iClip();
	clr = config.visuals.esp.ammo_color->get();

	if (info.m_bDormant)
		clr = config.visuals.esp.dormant_color->get();

	Box box;
	box.x = info.m_BoundingBox[0].x;
	box.y = info.m_BoundingBox[0].y;
	box.w = info.m_BoundingBox[1].x - info.m_BoundingBox[0].x;
	box.h = info.m_BoundingBox[1].y - info.m_BoundingBox[0].y;

	Box n_box = { box.x, box.y + box.h + 3, box.w, 2 };

	if (!weapon_info->iMaxClip1)
		return;

	auto max_ammo = weapon->m_iItemDefinitionIndex() == Awp && ammo > 5 ? 10 : weapon_info->iMaxClip1;

	float bar_width = ammo * (box.w + 1) / max_ammo;
	auto bar_width2 = box.w + 1;
	bool reloading = false;
	auto animlayer = player->GetAnimlayers()[1];

	if (animlayer.m_nSequence) {
		auto activity = player->SequenceActivity(animlayer.m_nSequence);
		reloading = activity == ACT_CSGO_RELOAD && animlayer.m_flWeight;

		if (reloading && animlayer.m_flCycle < 1.0f)
			bar_width = animlayer.m_flCycle * box.w;
	}

	float clr_alpha = clr.a / 255.f;
	Color background_color(8, 220 * info.m_flAlpha * clr_alpha);

	// Explicitly cast to ensure type matches
	Vector2 start(static_cast<float>(n_box.x - 1), static_cast<float>(n_box.y));
	Vector2 end(static_cast<float>(n_box.x + bar_width2 + 1), static_cast<float>(n_box.y + 4));

	Render->BoxFilled(start, end, background_color, 0);

	//Render::Engine::Rect(bbox.x + 1, bbox.y + bbox.h + 3, bar, 2, clr);
	Vector2 ammo_start(static_cast<float>(n_box.x), static_cast<float>(n_box.y + 1));
	Vector2 ammo_end(static_cast<float>(n_box.x + bar_width), static_cast<float>(n_box.y + 3));

	Render->BoxFilled(ammo_start, ammo_end, clr, 0);

	if (weapon->m_iClip() != weapon_info->iMaxClip1 && !reloading)
		Render->Text(std::to_string(ammo), ammo_end - Render->CalcTextSize(std::to_string(ammo), SmallFont) / 2 - Vector2(0, 1),
			Color(240, 240, 240, 255 * info.m_flAlpha * clr_alpha), SmallFont, TEXT_CENTERED | TEXT_OUTLINED);

	return;
}


void CWorldESP::DrawHealth(const ESPInfo_t& info) {
	if (!config.visuals.esp.options->get(2))
		return;

	Color clr(0, 255, 0);

	int roundness = 0; // DO NOT SET TO ANYTHING ABOVE 1 OR ITS GONNA LOOK DOGSHIT LMFAO, FOUND OUT THE HARD WAY - wooksi

	int health = info.m_nHealth;
	clr.r = std::clamp(health < 50 ? 250 : (100 - health) * 5, 120, 230);
	clr.g = std::clamp(health > 50 ? 250 : health * 5, 120, 230);
	clr.b = 120;

	if (config.visuals.esp.custom_health->get())
		clr = config.visuals.esp.custom_health_color->get();

	if (info.m_bDormant)
		clr = config.visuals.esp.dormant_color->get();

	clr.alpha_modulatef(info.m_flAlpha);
	float clr_alpha = clr.a / 255.f;

	int height = info.m_BoundingBox[1].y - info.m_BoundingBox[0].y;
	float health_fraction = std::clamp(1 - health / 100.f, 0.f, 1.f);
	Vector2 health_box_start = info.m_BoundingBox[0] - Vector2(6, 1);
	Vector2 health_box_end = Vector2(info.m_BoundingBox[0].x - 2, info.m_BoundingBox[1].y + 1);

	// Healthbar background
	Color background_color(8, 220 * info.m_flAlpha * clr_alpha);
	Render->BoxFilled(health_box_start, health_box_end, background_color, roundness);

	// Actual Healthbar
	Render->BoxFilled(health_box_start + Vector2(1, 1 + height * health_fraction), health_box_end - Vector2(1, 1), clr, roundness);

	float base_dmg = 100;
	if (ctx.weapon_info && (ctx.active_weapon->m_iItemDefinitionIndex() == Ssg08 || ctx.active_weapon->m_iItemDefinitionIndex() == Revolver)) {
		float distance = (Cheat.LocalPlayer->GetAbsOrigin() - info.m_vecOrigin).Length();
		base_dmg = ctx.weapon_info->iDamage * std::powf(ctx.weapon_info->flRangeModifier, distance * 0.002f);
		info.player->ScaleDamage(HITGROUP_STOMACH, ctx.weapon_info, base_dmg);
	}
	// TODO: maybe change font?
	if (health < base_dmg) {
		Render->Text(std::to_string(health), info.m_BoundingBox[0] - Vector2(6.f, -health_fraction * height + 5),
			Color(240, 240, 240, 255 * info.m_flAlpha * clr_alpha), SmallFont, TEXT_CENTERED | TEXT_OUTLINED);
	}
}


void CWorldESP::DrawName(const ESPInfo_t& info) {
	if (!config.visuals.esp.options->get(1))
		return;

	Color clr = config.visuals.esp.name_color->get();
	if (info.m_bDormant)
		clr = config.visuals.esp.dormant_color->get();

	clr.a *= info.m_flAlpha;

	Render->Text(info.player->GetName(), Vector2((info.m_BoundingBox[0].x + info.m_BoundingBox[1].x) * 0.5f, info.m_BoundingBox[0].y - 13), clr, Verdana, TEXT_CENTERED | TEXT_DROPSHADOW);
}

void CWorldESP::DrawFlags(const ESPInfo_t& info) {
	struct ESPFlag_t {
		std::string flag;
		Color color;

		ESPFlag_t(const std::string& f, Color c) : flag(f), color(c) {}
		ESPFlag_t(const char* f, Color c) : flag(f), color(c) {}
	};

	bool dormant = info.m_bDormant;

	auto& records = LagCompensation->records(info.player->EntIndex());

	LagRecord* record = nullptr;
	if (!records.empty())
		record = &records.back();

	std::vector<ESPFlag_t> flags;

	if (config.visuals.esp.flags->get(0)) {
		std::string str = "";
		if (info.player->m_ArmorValue() > 0)
			str = "K";
		if (info.player->m_bHasHelmet())
			str = "HK";
		if (!str.empty())
			flags.emplace_back(str, Color(215, 255 * info.m_flAlpha));
	}

	bool shifting = record && record->shifting_tickbase;

	if (config.visuals.esp.flags->get(4) && info.player->EntIndex() == PlayerResource->m_iPlayerC4())
		flags.emplace_back("BOMB", Color(210, 0, 40, 255 * info.m_flAlpha));

	if (config.visuals.esp.flags->get(1) && info.player->m_bIsScoped() && !dormant)
		flags.emplace_back("ZOOM", Color(120, 160, 200, 255 * info.m_flAlpha));

	if (config.visuals.esp.flags->get(3) && record && (shifting || (record->m_flSimulationTime < record->m_flServerTime - TICKS_TO_TIME(7.f))) && !dormant)
		flags.emplace_back("X", shifting ? Color(210, 0, 40, 255 * info.m_flAlpha) : Color(215, 255 * info.m_flAlpha));

	if (config.visuals.esp.flags->get(2) && info.m_bFakeDuck && !dormant)
		flags.emplace_back("FD", Color(215, 255 * info.m_flAlpha));

	if (config.visuals.esp.flags->get(5) && info.m_bBreakingLagComp && !dormant)
		flags.emplace_back("LC", Color(210, 0, 40, 255 * info.m_flAlpha));

	if (config.visuals.esp.flags->get(7) && info.m_bHit && Cheat.LocalPlayer->IsAlive())
		flags.emplace_back("HIT", Color(215, 255 * info.m_flAlpha));

	if (config.visuals.esp.flags->get(8) && !records.empty()) {
		bool onshot = false;
		for (auto it = records.rbegin(); it != records.rend(); it++) {
			auto record = &*it;
			if (!LagCompensation->ValidRecord(record)) {
				if (record->breaking_lag_comp || record->invalid)
					break;

				continue;
			}

			if (record->shooting) {
				onshot = true;
				break;
			}
		}

		if (onshot)
			flags.emplace_back("O", Color(215, 255 * info.m_flAlpha));
	}

	if (config.visuals.esp.flags->get(6) && record && !dormant && Cheat.LocalPlayer->IsAlive()) {
		std::string rtype;
		switch (record->resolver_data.resolver_type)
		{
		case ResolverType::NONE:
			rtype = "N";
			break;
		case ResolverType::FREESTAND:
			rtype = "FS";
			break;
		case ResolverType::LOGIC:
			rtype = "L";
			break;
		case ResolverType::ANIM:
			rtype = "A";
			break;
		case ResolverType::OT2ANIM:
			rtype = "OT";
			break;
		case ResolverType::BRUTEFORCE:
			rtype = "B";
			break;
		case ResolverType::MEMORY:
			rtype = "M";
			break;
		case ResolverType::DEFAULT:
			rtype = "D";
			break;
		default:
			break;
		}
		flags.emplace_back(std::format("{}[{}]", rtype, (int)(record->resolver_data.side * info.player->GetMaxDesyncDelta())), Color(210, 255 * info.m_flAlpha));
	}

	int line_offset = 0;
	const Color dormant_color = config.visuals.esp.dormant_color->get().alpha_modulatef(info.m_flAlpha);
	for (const auto& flag : flags) {
		Render->Text(flag.flag, Vector2(info.m_BoundingBox[1].x + 3, info.m_BoundingBox[0].y + line_offset), dormant ? dormant_color : flag.color, SmallFont, TEXT_OUTLINED);
		line_offset += 10;
	}

	//if (record) {
	//	Render->Line(Render->WorldToScreen(record->m_vecOrigin), Render->WorldToScreen(record->m_vecOrigin + record->m_vecVelocity), Color());
	//	Render->Text(std::to_string(record->m_vecVelocity.Q_Length()), Render->WorldToScreen(record->m_vecOrigin + record->m_vecVelocity), Color(), SmallFont, TEXT_OUTLINED);
	//}
}

void CWorldESP::DrawWeapon(const ESPInfo_t& info) {
	if (!config.visuals.esp.options->get(4) && !config.visuals.esp.options->get(5))
		return;

	if (!info.m_iActiveWeapon)
		return;

	auto weapon_data = WeaponSystem->GetWeaponData(info.m_iActiveWeapon);

	if (!weapon_data)
		return;

	std::string weap = info.player->GetActiveWeapon()->GetName(weapon_data);
	int current_offset = 0;
	int current_offset_text = 0;
	if (config.visuals.esp.options->get(3)) {
		current_offset += 7;
		current_offset_text += 7;
	}

	if (config.visuals.esp.options->get(4)) {
		Render->Text(weap, Vector2((info.m_BoundingBox[0].x + info.m_BoundingBox[1].x) / 2, info.m_BoundingBox[1].y + current_offset_text + 1), info.m_bDormant ? config.visuals.esp.dormant_color->get().alpha_modulatef(info.m_flAlpha) : config.visuals.esp.weapon_text_color->get().alpha_modulatef(info.m_flAlpha), SmallFont, TEXT_OUTLINED | TEXT_CENTERED);
		current_offset += 7;
	}

	if (config.visuals.esp.options->get(5)) {
		auto& wicon = WeaponIcons->GetIcon(info.m_iActiveWeapon);

		if (wicon.texture) {
			Render->Image(wicon, Vector2((info.m_BoundingBox[0].x + info.m_BoundingBox[1].x) / 2 - wicon.width * 0.5f + 1, info.m_BoundingBox[1].y + 3 + current_offset + 1), Color(8, (int)(info.m_flAlpha * 125)));
			Render->Image(wicon, Vector2((info.m_BoundingBox[0].x + info.m_BoundingBox[1].x) / 2 - wicon.width * 0.5f, info.m_BoundingBox[1].y + 3 + current_offset), info.m_bDormant ? config.visuals.esp.dormant_color->get().alpha_modulatef(info.m_flAlpha) : config.visuals.esp.weapon_icon_color->get().alpha_modulatef(info.m_flAlpha));
		}
	}
}

void CWorldESP::OtherESP() {
	if (!Cheat.InGame)
		return;

	RenderDebugMessages();

	for (int i = 0; i < EntityList->GetHighestEntityIndex(); i++) {
		CBaseEntity* ent = EntityList->GetClientEntity(i);

		if (!ent || ent->m_bDormant())
			continue;

		auto classId = ent->GetClientClass();

		if (!classId)
			continue;

		if (classId->m_ClassID == C_BASE_CS_GRENADE_PROJECTILE || classId->m_ClassID == C_MOLOTOV_PROJECTILE || classId->m_ClassID == C_SMOKE_GRENADE_PROJECTILE || classId->m_ClassID == C_DECOY_PROJECTILE || classId->m_ClassID == C_INFERNO)
			DrawGrenade(reinterpret_cast<CBaseGrenade*>(ent), classId);

		if (classId->m_ClassID == C_C4 || classId->m_ClassID == C_PLANTED_C4)
			DrawBomb(ent, classId);
	}
}

void CWorldESP::DrawGrenade(CBaseGrenade* grenade, ClientClass* cl_class) {
	if (!config.visuals.other_esp.grenades->get())
		return;

	if (cl_class->m_ClassID == C_INFERNO) {
		CBasePlayer* owner = reinterpret_cast<CBasePlayer*>(EntityList->GetClientEntityFromHandle(grenade->m_hOwnerEntity()));
		CBasePlayer* local = EntityList->GetLocalOrSpec();

		if (owner != local && owner->m_iTeamNum() == local->m_iTeamNum() && (!cvars.mp_friendlyfire->GetInt() || cvars.ff_damage_reduction_grenade->GetFloat() == 0.f))
			return;

		Vector2 pos = Render->WorldToScreen(grenade->GetAbsOrigin());

		if (pos.x <= 0.f || pos.y <= 0.f || pos.x >= Cheat.ScreenSize.x || pos.y >= Cheat.ScreenSize.y)
			pos = Render->GetOOF(grenade->GetAbsOrigin()) * (Cheat.ScreenSize * 0.5f - Vector2(50, 50)) + Cheat.ScreenSize * 0.5f;

		Vector camera_pos = local->GetAbsOrigin();

		if (Cheat.LocalPlayer->m_iObserverMode() == OBS_MODE_ROAMING)
			camera_pos = ctx.camera_postion;

		float distance = (camera_pos - grenade->GetAbsOrigin()).Q_Length();

		if (distance > 550)
			return;

		float distance_alpha = std::clamp(1.f - (distance - 500.f) / 50.f, 0.f, 1.f);
		float circle_radius = 29.f - std::clamp((distance - 180.f) / 100.f, 0.f, 6.f);

		float alpha = distance_alpha;
		float end_time = grenade->m_flInfernoSpawnTime() + 7.03125f;

		if (end_time - 0.25f < GlobalVars->curtime)
			alpha *= (end_time - GlobalVars->curtime) * 4.f;
		else if (GlobalVars->curtime - grenade->m_flInfernoSpawnTime() < 0.1667f)
			alpha *= (GlobalVars->curtime - grenade->m_flInfernoSpawnTime()) * 6.f;

		Render->CircleFilled(pos, circle_radius, Color(16, 16, 16, 190 * alpha));
		Render->GlowCircle2(pos, circle_radius - 2, Color(40, 40, 40, 230 * alpha), Color(20, 20, 20, 230 * alpha));
		Render->GlowCircle(pos, circle_radius - 4, Color(255, 50, 50, std::clamp((380 - distance) / 200.f, 0.f, 1.f) * 215 * alpha));

		Render->Image(Resources::Inferno, pos - Vector2(15, 15), Color(255, 255, 255, 230 * alpha));

		return;
	}

	CBasePlayer* thrower = grenade->GetThrower();

	bool thrower_teammate = thrower && thrower->IsTeammate() && (cvars.mp_friendlyfire->GetInt() == 0 || cvars.ff_damage_reduction_grenade->GetFloat() == 0.f) && thrower != Cheat.LocalPlayer;

	int weapId = -1;
	std::string name;
	float alpha = 1.f;

	switch (grenade->GetGrenadeType()) {
	case GRENADE_TYPE_DECOY:
		name = "DECOY";
		break;
	case GRENADE_TYPE_FIRE:
		name = "MOLLY";
		weapId = Molotov;
		break;
	case GRENADE_TYPE_SMOKE:
		name = "SMOKE";
		if (grenade->m_nSmokeEffectTickBegin() > 0)
			alpha = std::clamp((17.5f - TICKS_TO_TIME(GlobalVars->tickcount - grenade->m_nSmokeEffectTickBegin())) / 1.5f, 0.f, 1.f);
		break;
	case GRENADE_TYPE_EXPLOSIVE:
		const model_t* model = grenade->GetModel();
		if (!model)
			break;
		studiohdr_t* studioModel = ModelInfoClient->GetStudioModel(model);
		if (!studioModel)
			break;

		if (!strstr(studioModel->szName, "fraggrenade")) {
			name = "FLASH";
			break;
		}

		if (grenade->m_nExplodeEffectTickBegin() > 0)
			break;

		name = "FRAG";
		weapId = HeGrenade;
		break;
	}

	if (!name.empty()) {
		Vector2 pos = Render->WorldToScreen(grenade->GetAbsOrigin());
		if (!pos.Invalid())
			Render->Text(name, pos + Vector2(0, 8), Color(230, 255 * alpha), SmallFont, TEXT_OUTLINED | TEXT_CENTERED);
	}

	if (weapId == -1)
		return;

	if (config.visuals.other_esp.grenade_proximity_warning->get() && !thrower_teammate)
		NadeWarning->Warning(grenade, weapId);
}

void CWorldESP::DrawBomb(CBaseEntity* ent, ClientClass* cl_class) {
	if (!config.visuals.other_esp.bomb->get())
		return;

	Vector2 pos = Render->WorldToScreen(ent->GetAbsOrigin());

	if (pos.Invalid())
		return;

	pos += Vector2(0, 8);

	if (cl_class->m_ClassID == C_PLANTED_C4) {
		Render->Text("BOMB", pos, config.visuals.other_esp.bomb_color->get(), SmallFont, TEXT_CENTERED | TEXT_OUTLINED);

		CPlantedC4* planted_c4 = reinterpret_cast<CPlantedC4*>(ent);
		float blow_time = planted_c4->m_flC4Blow();
		if (blow_time > GlobalVars->curtime && !planted_c4->m_bBombDefused()) {
			CBasePlayer* bomb_defuser = reinterpret_cast<CBasePlayer*>(EntityList->GetClientEntityFromHandle(planted_c4->m_hBombDefuser()));

			if (bomb_defuser != nullptr) {
				Render->Text(std::format("DEF {:.1f}S", planted_c4->m_flDefuseCountDown() - GlobalVars->curtime), pos + Vector2(0, 10), planted_c4->m_flDefuseCountDown() > planted_c4->m_flC4Blow() ? Color(255, 0, 0) : Color(255), SmallFont, TEXT_CENTERED | TEXT_OUTLINED);
			}
			else {
				Render->Text(std::format("{:.1f}S", planted_c4->m_flC4Blow() - GlobalVars->curtime), pos + Vector2(0, 10), Color(255), SmallFont, TEXT_CENTERED | TEXT_OUTLINED);
			}
		}
	}
	else {
		CC4* c4 = reinterpret_cast<CC4*>(ent);

		CBasePlayer* owner = reinterpret_cast<CBasePlayer*>(EntityList->GetClientEntityFromHandle(c4->m_hOwner()));

		if (!GameRules())
			return;

		if (!owner || c4->m_bStartedArming())
			Render->Text("BOMB", pos, config.visuals.other_esp.bomb_color->get(), SmallFont, TEXT_CENTERED | TEXT_OUTLINED);

		if (!c4->m_bStartedArming())
			return;

		float round_end_time = GameRules()->m_fRoundStartTime() + GameRules()->m_iRoundTime();

		Render->Text(std::format("PLANT: {:.1f}S", c4->m_fArmedTime() - GlobalVars->curtime), pos + Vector2(0, 10), c4->m_fArmedTime() > round_end_time ? Color(255, 0, 0) : Color(255), SmallFont, TEXT_CENTERED | TEXT_OUTLINED);
	}
}

void CWorldESP::AddHitmarker(const Vector& position) {
	hit_markers.emplace_back(Hitmarker_t{ position, GlobalVars->realtime });
}

void CWorldESP::AddDamageMarker(const Vector& position, int damage) {
	damage_markers.emplace_back(DamageMarker_t{ position, GlobalVars->realtime, damage });
}

void CWorldESP::RenderMarkers() {
	if (!Cheat.InGame)
		return;

	for (auto it = damage_markers.begin(); it != damage_markers.end();) {
		if (GlobalVars->realtime - it->time > 1.5f) {
			it = damage_markers.erase(it);
			continue;
		}

		float timer = GlobalVars->realtime - it->time;
		float alpha = std::clamp((1.5f - timer) * 2.f, 0.f, 1.f);

		Vector world_pos = it->position + Vector(0, 0, timer * 30.f);
		Vector2 pos = Render->WorldToScreen(world_pos);

		if (pos.Invalid()) {
			it++;
			continue;
		}

		Render->Text(std::to_string(it->damage), pos, config.visuals.esp.damage_marker_color->get().alpha_modulatef(alpha), Verdana, TEXT_CENTERED | TEXT_DROPSHADOW);

		it++;
	}

	for (auto it = hit_markers.begin(); it != hit_markers.end();) {
		if (GlobalVars->realtime - it->time > 3.f) {
			it = hit_markers.erase(it);
			continue;
		}

		float timer = GlobalVars->realtime - it->time;
		float alpha = std::clamp(3.f - timer, 0.f, 1.f);

		Vector2 pos = Render->WorldToScreen(it->position);

		if (pos.Invalid()) {
			it++;
			continue;
		}

		Render->Line(pos + Vector2(2, 2), pos + Vector2(5, 5), config.visuals.esp.hitmarker_color->get().alpha_modulatef(alpha));
		Render->Line(pos - Vector2(2, 2), pos - Vector2(5, 5), config.visuals.esp.hitmarker_color->get().alpha_modulatef(alpha));
		Render->Line(pos + Vector2(-2, 2), pos + Vector2(-5, 5), config.visuals.esp.hitmarker_color->get().alpha_modulatef(alpha));
		Render->Line(pos + Vector2(2, -2), pos + Vector2(5, -5), config.visuals.esp.hitmarker_color->get().alpha_modulatef(alpha));

		it++;
	}
}

void CWorldESP::SpinningStar(const ESPInfo_t& info)
{
	if (!Cheat.InGame || !Cheat.LocalPlayer)
		return;

	QAngle vang;
	EngineClient->GetViewAngles(vang);

	Vector local_origin = info.player->GetAbsOrigin();
	const Vector& origin = info.m_vecOrigin;

	int arrow_size = 10;
	float arrow_distance = 20;

	const float rotation = DEG2RAD(vang.yaw - Math::AngleFromVectors(local_origin, origin).y - 90.f);

	Vector2 center = Vector2(Cheat.ScreenSize.x / 2, Cheat.ScreenSize.y / 2);

	Vector2 position =
	{
		center.x + arrow_distance * std::cos(rotation),
		center.y + arrow_distance * std::sin(rotation)
	};

	Vector2 points[3] =
	{
		Vector2(position.x - arrow_size, position.y - arrow_size),
		Vector2(position.x + arrow_size, position.y),
		Vector2(position.x - arrow_size, position.y + arrow_size)
	};

	Math::RotateTrianglePoints(points, rotation);

	float width = 5.f;

	auto angle = vang.pitch - Math::AngleFromVectors(Cheat.LocalPlayer->GetEyePosition(), info.m_vecOrigin).y - 90.f;

	Color clr = config.visuals.esp.box_color->get();
	if (info.m_bDormant)
		clr = config.visuals.esp.dormant_color->get();

	clr.a *= info.m_flAlpha;

	Render->Arc(Vector2(Cheat.ScreenSize.x / 2, Cheat.ScreenSize.y / 2), 256, angle - width, angle + width, Color(255, 255, 255, 150 * clr.a / 255), 4.f);
	Render->Arc(Vector2(Cheat.ScreenSize.x / 2, Cheat.ScreenSize.y / 2), 250, angle - width, angle + width, Color(255, 255, 255, 150 * clr.a / 255), 1.5f);

}

void CWorldESP::AddDebugMessage(std::string msg) {
	bool dont = false;

	if (DebugMessages.size()) {
		for (int i = 0; i < DebugMessages.size(); ++i) {
			auto msgs = DebugMessages[i];

			if (msgs.find(msg) != std::string::npos)
				dont = true;
		}
	}

	if (dont) {
		return;
	}

	DebugMessages.push_back(msg);
}

static void render_indic(Vector2 pos, std::string text, Color col, float dst)
{
	auto ts = Render->CalcTextSize(text, CalibriBold);
	//config.misc.miscellaneous.Accent->get()
	Render->GradientBox(Vector2(5, pos.y + 3 - dst), Vector2(pos.x + (ts.x) / 2, pos.y + 37 - dst), Color(0, 0), Color(config.misc.miscellaneous.Accent->get().r, config.misc.miscellaneous.Accent->get().g, config.misc.miscellaneous.Accent->get().b, 50), Color(0, 0), Color(config.misc.miscellaneous.Accent->get().r, config.misc.miscellaneous.Accent->get().g, config.misc.miscellaneous.Accent->get().b, 50));
	Render->GradientBox(Vector2(pos.x + (ts.x) / 2, pos.y + 3 - dst), Vector2(pos.x + (ts.x) + 28, pos.y + 37 - dst), Color(config.misc.miscellaneous.Accent->get().r, config.misc.miscellaneous.Accent->get().g, config.misc.miscellaneous.Accent->get().b, 50), Color(0, 0), Color(config.misc.miscellaneous.Accent->get().r, config.misc.miscellaneous.Accent->get().g, config.misc.miscellaneous.Accent->get().b, 50), Color(0, 0));
	Render->Text(text, Vector2(pos.x, pos.y + 4 - dst), col, CalibriBold, TEXT_DROPSHADOW);
}
HWND spotify_hwnd = nullptr;
float last_hwnd_time = 0.0f;
std::string song_title = "spotify not running";
#include <psapi.h>
void spotishit()
{
	if ((!spotify_hwnd || spotify_hwnd == INVALID_HANDLE_VALUE) && last_hwnd_time < GlobalVars->realtime + 2.f) {
		for (HWND hwnd = GetTopWindow(0); hwnd; hwnd = GetWindow(hwnd, GW_HWNDNEXT)) {
			last_hwnd_time = GlobalVars->realtime;

			if (!IsWindowVisible(hwnd))
				continue;

			int length = GetWindowTextLengthW(hwnd);
			if (length == 0)
				continue;

			WCHAR filename[300];
			DWORD pid;
			GetWindowThreadProcessId(hwnd, &pid);

			HANDLE spotify_handle = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, pid);
			K32GetModuleFileNameExW(spotify_handle, nullptr, filename, 300);

			std::wstring sane_filename{ filename };
			CloseHandle(spotify_handle);

			if (sane_filename.find(L"Spotify.exe") != std::string::npos)
				spotify_hwnd = hwnd;
		}
	}
	else if (spotify_hwnd && spotify_hwnd != INVALID_HANDLE_VALUE) {
		WCHAR title[300];

		if (!GetWindowTextW(spotify_hwnd, title, 300)) {
			spotify_hwnd = nullptr;
		}
		else {
			std::wstring sane_title{ title };
			std::string Title = "";
			std::string Song(sane_title.begin(), sane_title.end());
			Title += Song;

			if (sane_title.find(L"-") != std::string::npos) {
				song_title = Title;
			}
			else if (sane_title.find(L"Advertisment") != std::string::npos) {
				song_title = "advertisment";
			}
			else if (sane_title.find(L"Spotify") != std::string::npos) {
				song_title = "paused";
			}
			else {
				song_title = "unable to get spotify info";
			}
		}
	}
}

#include "../RageBot/Exploits.h"

Color LerpColor(const Color& col1, const Color& col2, float t) {
	int r = (int)(col1.r + t * (col2.r - col1.r));
	int g = (int)(col1.g + t * (col2.g - col1.g));
	int b = (int)(col1.b + t * (col2.b - col1.b));
	int a = (int)(col1.a + t * (col2.a - col1.a));

	return Color(r, g, b, a);
}

Color GetPingColor(int ping) {
	Color green = Color(200, 255, 82, 255);
	Color red = Color(255, 0, 0, 255);
	if (ping <= 50) {
		return green;
	}

	int clampedPing = std::clamp(ping, 50, 100);

	float t = (float)(clampedPing - 50) / 50.0f;

	return LerpColor(green, red, t);
}

Color GetFPSColor(int fps) {
	Color green = Color(200, 255, 82, 255);
	Color red = Color(255, 0, 0, 255);
	if (fps <= 50) {
		return red;
	}

	int clampedFps = std::clamp(fps, 50, 100);

	float t = (float)(clampedFps - 50) / 50.0f;

	return LerpColor(red, green, t);
}


void CWorldESP::RenderDebugMessages() {
	//spotishit();

	////insp: mio client for mc
	//if (config.misc.miscellaneous.watermark->get()) {

	//	std::string watermarkMainText = "Memedora ";
	//	std::string watermarkVersionText = "v2.1.882";

	//	Vector2 mainTextSize = Render->CalcTextSize(watermarkMainText.c_str(), VerdanaMisc);
	//	Vector2 versionTextSize = Render->CalcTextSize(watermarkVersionText.c_str(), VerdanaMisc);

	//	Vector2 watermarkPosition(10.0f, 10.0f);
	//	Render->Text(watermarkMainText.c_str(), watermarkPosition, Color(163, 163, 163, 255), VerdanaMisc, TEXT_DROPSHADOW);

	//	Vector2 versionPosition = Vector2(watermarkPosition.x + mainTextSize.x + 4.0f, watermarkPosition.y);
	//	Render->Text(watermarkVersionText.c_str(), versionPosition, Color(255, 255, 255, 255), VerdanaMisc);


	//	Vector2 spotifySize = Render->CalcTextSize(song_title.c_str(), VerdanaMisc);

	//	Vector2 spotifyPosition(watermarkPosition.x, watermarkPosition.y + mainTextSize.y + 3.0f);
	//	Render->Text(song_title.c_str(), spotifyPosition, Color(163, 163, 163, 255), VerdanaMisc, TEXT_DROPSHADOW);
	//}



	//if (config.misc.miscellaneous.debug_logs->get()) {
	//	for (size_t i{ }; i < DebugMessagesSane.size(); ++i) {
	//		auto& indicator = DebugMessagesSane[i];
	//		Vector2 size = Render->CalcTextSize(indicator, Verdana);


	//		Vector2 textPosition(Cheat.ScreenSize.x - static_cast<float>(size.x) - 30, 12.0f + (12.0f * i));


	//		Vector2 boxStart = textPosition;
	//		Vector2 boxEnd = Vector2(textPosition.x + size.x, textPosition.y + size.y);
	//		Render->GradientBox(boxStart, boxEnd, Color(0, 0, 0, 50), Color(0, 0, 0, 0), Color(0, 0, 0, 0), Color(0, 0, 0, 50));


	//		Render->Text(indicator, textPosition, Color(220, 220, 220, 255), Verdana);
	//	}
	//}

	int selfX = 28;
	int selfY = Cheat.ScreenSize.y - 350;
	Vector2 pos(28, Cheat.ScreenSize.y - 350);

	float dst = 0.f;

	std::vector<std::pair<std::string, Color>> activeIndicators;



	/*if (config.misc.miscellaneous.indicators->get()) {

		if (config.ragebot.aimbot.dormant_aim_key->get()) {
			render_indic(pos, "DA", Color(200, 200, 200, 255), dst);
			dst += 41.f;
		}
		if (config.misc.miscellaneous.ping_spike->get()) {
			render_indic(pos, "PING", Color(143, 194, 21, 255), dst);
			dst += 41.f;
		}
		if (config.ragebot.aimbot.doubletap_key->get() && !config.antiaim.misc.fake_duck->get()) {
			render_indic(pos, "DT", (float)ctx.tickbase_shift / (float)Exploits->MaxTickbaseShift() != 1 ? Color(200, 0, 50, 255) : Color(200, 200, 200, 255), dst);
			dst += 41.f;
		}
		if (config.ragebot.aimbot.hide_shots_key->get()) {
			render_indic(pos, "OSAA", Color(200, 200, 200, 255), dst);
			dst += 41.f;
		}
		if (config.ragebot.aimbot.peek_assist_keybind->get()) {
			render_indic(pos, "FS", Color(200, 200, 200, 255), dst);
			dst += 41.f;
		}
		if (config.antiaim.misc.fake_duck->get()) {
			render_indic(pos, "DUCK", Color(200, 200, 200, 255), dst);
			dst += 41.f;
		}
		if (config.ragebot.aimbot.minimum_damage_override_key->get()) {
			render_indic(pos, "MD", Color(200, 200, 200, 255), dst);
			dst += 41.f;
		}
		if (config.ragebot.aimbot.force_safepoint->get()) {
			render_indic(pos, "SAFE", Color(200, 200, 200, 255), dst);
			dst += 41.f;
		}
		if (config.ragebot.aimbot.force_body_aim->get()) {
			render_indic(pos, "BAIM", Color(200, 200, 200, 255), dst);
			dst += 41.f;
		}
	}*/

		if (config.misc.miscellaneous.bar->get()) {
			static int x = 0;
			static int y = 0;

			if (!x || !y)
				x = Cheat.ScreenSize.x;
				y = Cheat.ScreenSize.y;

			Vector2 scr = Vector2(x / 2, y);

			auto& velo = Cheat.LocalPlayer->m_vecAbsVelocity();
			int speed = velo.Length();

			auto nci = EngineClient->GetNetChannelInfo();
			auto ping = 1.f / nci->GetLatency(FLOW_INCOMING);

			auto var = 1.f / GlobalVars->absoluteframetime - 1 / GlobalVars->frametime;

			auto fps = 1.f / GlobalVars->absoluteframetime;

			Render->GradientBox(
				Vector2(scr.x - 120 - 50 - 20 - 180, y - 25),
				Vector2(scr.x - 120 - 50 - 20 - 180 + 370, y),
				Color(0, 0, 0, 0),
				Color(config.misc.miscellaneous.Accent->get().r, config.misc.miscellaneous.Accent->get().g, config.misc.miscellaneous.Accent->get().b, 100),
				Color(0, 0, 0, 0),
				Color(config.misc.miscellaneous.Accent->get().r, config.misc.miscellaneous.Accent->get().g, config.misc.miscellaneous.Accent->get().b, 100)
			);

			Render->GradientBox(
				Vector2(scr.x, y - 25),
				Vector2(scr.x + 420, y),
				Color(config.misc.miscellaneous.Accent->get().r, config.misc.miscellaneous.Accent->get().g, config.misc.miscellaneous.Accent->get().b, 100),
				Color(0, 0, 0, 0),
				Color(config.misc.miscellaneous.Accent->get().r, config.misc.miscellaneous.Accent->get().g, config.misc.miscellaneous.Accent->get().b, 100),
				Color(0, 0, 0, 0)
			);

			Render->Text(std::to_string((int)ping).c_str(), Vector2(scr.x - 80 - 50, y - 18), GetPingColor(ping), Verdana, TEXT_OUTLINED | TEXT_DROPSHADOW);
			Render->Text("PING", Vector2(scr.x - 80 - 50 + 22, y - 16), Color(255, 255, 255, 255), SmallFont, TEXT_OUTLINED | TEXT_DROPSHADOW);

			Render->Text(std::to_string((int)fps).c_str(), Vector2(scr.x - 10 - 50, y - 18), GetFPSColor(fps), Verdana, TEXT_OUTLINED | TEXT_DROPSHADOW);
			Render->Text("FPS", Vector2(scr.x - 10 - 50 + 26, y - 16), Color(255, 255, 255, 255), SmallFont, TEXT_OUTLINED | TEXT_DROPSHADOW);

			Render->Text(std::to_string((int)var).c_str(), Vector2(scr.x + 10, y - 18), Color(200, 255, 82, 255), Verdana, TEXT_OUTLINED | TEXT_DROPSHADOW);
			Render->Text("VAR", Vector2(scr.x + 10 + 22, y - 16), Color(255, 255, 255, 255), SmallFont, TEXT_OUTLINED | TEXT_DROPSHADOW);

			Render->Text(std::to_string((int)speed).c_str(), Vector2(scr.x + 80, y - 18), Color(200, 255, 82, 255), Verdana, TEXT_OUTLINED | TEXT_DROPSHADOW);
			Render->Text("SPEED", Vector2(scr.x + 80 + 22, y - 16), Color(255, 255, 255, 255), SmallFont, TEXT_OUTLINED | TEXT_DROPSHADOW);
		}

		//static std::vector<float> smoothYPositions(activeIndicators.size(), selfY);

		//if (smoothYPositions.size() != activeIndicators.size()) {
		//	smoothYPositions.resize(activeIndicators.size(), selfY);
		//}

		//for (size_t i = 0; i < activeIndicators.size(); ++i) {
		//	const auto& [text, textColor] = activeIndicators[i];

		//	Indics(text, textColor, spacing * i, smoothYPositions[i]);
		//}
}
