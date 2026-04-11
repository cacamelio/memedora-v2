#include "Resolver.h"

#include <algorithm>
#include "../../SDK/Interfaces.h"
#include "../../SDK/Misc/CBasePlayer.h"
#include "LagCompensation.h"
#include "../../SDK/Globals.h"
#include "AnimationSystem.h"


#include "../../Utils/Console.h"

CResolver* Resolver = new CResolver;

constexpr int YAW_CACHE_SIZE = 8;
constexpr float JITTER_THRESHOLD = 10.f;
constexpr int STATIC_THRESHOLD = 3;
constexpr int JITTER_THRESHOLD_TICKS = 5;

float CResolver::GetTime() {
	if (!Cheat.LocalPlayer)
		return GlobalVars->curtime;

	return TICKS_TO_TIME(Cheat.LocalPlayer->m_nTickBase());
}

float FindAvgYaw(const std::deque<LagRecord>& records) {
	float sin_sum = 0.f;
	float cos_sum = 0.f;

	for (int i = records.size() - 2; i > records.size() - 6; i--) {
		const LagRecord* record = &records.at(i);
		float eyeYaw = record->m_angEyeAngles.yaw;

		sin_sum += std::sinf(DEG2RAD(eyeYaw));
		cos_sum += std::cosf(DEG2RAD(eyeYaw));
	}

	return RAD2DEG(std::atan2f(sin_sum, cos_sum));
}

void CResolver::Reset(CBasePlayer* pl) {
	if (pl) {
		resolver_data[pl->EntIndex()].reset();
		return;
	}

	for (int i = 0; i < 64; ++i) {
		resolver_data[i].reset();
	}
}

R_PlayerState CResolver::DetectPlayerState(CBasePlayer* player, AnimationLayer* animlayers) {
	if (!(player->m_fFlags() & FL_ONGROUND))
		return R_PlayerState::AIR;

	CCSGOPlayerAnimationState* animstate = player->GetAnimstate();

	if (player->m_vecVelocity().Length2DSqr() > 256.f && animstate->flWalkToRunTransition > 0.8f && animlayers[ANIMATION_LAYER_MOVEMENT_MOVE].m_flPlaybackRate > 0.0001f)
		return R_PlayerState::MOVING;

	return R_PlayerState::STANDING;
}

R_AntiAimType CResolver::DetectAntiAim(CBasePlayer* player, const std::deque<LagRecord>& records) {
	if (records.size() < 12)
		return R_AntiAimType::NONE;

	int jitteredRecords = 0;
	int staticRecords = 0;
	float avgDelta = 0.f;
	float prevEyeYaw = player->m_angEyeAngles().yaw;

	for (int i = records.size() - 2; i > records.size() - 10; i--) {
		const LagRecord* record = &records.at(i);
		float eyeYaw = record->m_angEyeAngles.yaw;

		float delta = std::abs(Math::AngleDiff(eyeYaw, prevEyeYaw));

		avgDelta += delta;

		if (delta > 32.f)
			jitteredRecords++;
		else
			staticRecords++;

		prevEyeYaw = eyeYaw;
	}

	if (jitteredRecords > staticRecords)
		return R_AntiAimType::JITTER;

	if (avgDelta * 0.5f < 30.f)
		return R_AntiAimType::STATIC;

	return R_AntiAimType::UNKNOWN;
}

float ValveAngleDiff(float destAngle, float srcAngle)
{
	float delta;

	delta = fmodf(destAngle - srcAngle, 360.0f);
	if (destAngle > srcAngle)
	{
		if (delta >= 180)
			delta -= 360;
	}
	else
	{
		if (delta <= -180)
			delta += 360;
	}
	return delta;
}


void CResolver::SetupLayer(LagRecord* record, int idx, float delta) {
	CCSGOPlayerAnimationState* animstate = record->player->GetAnimstate();

	QAngle angles = record->player->m_angEyeAngles();

	animstate->flFootYaw = Math::AngleNormalize(angles.yaw + delta);

	Vector vel = record->player->m_vecVelocity();
	float flRawYawIdeal = atan2(-vel.y, -vel.x) * 180.f / M_PI;
	if (flRawYawIdeal < 0)
		flRawYawIdeal += 360;

	animstate->flMoveYaw = Math::AngleNormalize(ValveAngleDiff(flRawYawIdeal, animstate->flFootYaw));
	if (record->prev_record)
		memcpy(record->player->GetAnimlayers(), record->prev_record->animlayers, sizeof(AnimationLayer) * 13);

	animstate->ForceUpdate();
	animstate->Update(angles);

	auto& resolver_layer = record->resolver_data.layers[idx];
	resolver_layer.desync = delta;
	resolver_layer.delta = std::abs(record->animlayers[ANIMATION_LAYER_MOVEMENT_MOVE].m_flPlaybackRate - record->player->GetAnimlayers()[ANIMATION_LAYER_MOVEMENT_MOVE].m_flPlaybackRate) * 1000.f;

	*animstate = *AnimationSystem->GetUnupdatedAnimstate(record->player->EntIndex());
}

void CResolver::SetupResolverLayers(CBasePlayer* player, LagRecord* record) {
	SetupLayer(record, 0, 0.f);
	SetupLayer(record, 1, record->resolver_data.max_desync_delta);
	SetupLayer(record, 2, -record->resolver_data.max_desync_delta);
	SetupLayer(record, 3, record->resolver_data.max_desync_delta * 0.6f);
	SetupLayer(record, 4, -record->resolver_data.max_desync_delta * 0.6f);
}

void CResolver::DetectFreestand(CBasePlayer* player, LagRecord* record, const std::deque<LagRecord>& records) {
	if (records.size() < 16)
		return;

	Vector eyePos = player->m_vecOrigin() + Vector(0, 0, 64 - player->m_flDuckAmount() * 16.f);

	Vector forward = (Cheat.LocalPlayer->m_vecOrigin() - player->m_vecOrigin()).Q_Normalized();

	float notModifiedYaw = player->m_angEyeAngles().yaw;

	if (record->resolver_data.antiaim_type != R_AntiAimType::STATIC)
		notModifiedYaw = FindAvgYaw(records);

	Vector right = Math::AngleVectors(QAngle(5.f, notModifiedYaw + 90.f, 0));

	Vector negPos = eyePos - right * 23.f;
	Vector posPos = eyePos + right * 23.f;

	CTraceFilterWorldAndPropsOnly filter;
	Ray_t rayNeg(negPos, negPos + forward * 128.f);
	Ray_t rayPos(posPos, posPos + forward * 128.f);
	CGameTrace negTrace, posTrace;

	EngineTrace->TraceRay(rayNeg, MASK_SHOT_HULL | CONTENTS_GRATE, &filter, &negTrace);
	EngineTrace->TraceRay(rayPos, MASK_SHOT_HULL | CONTENTS_GRATE, &filter, &posTrace);

	if (negTrace.startsolid && posTrace.startsolid) {
		record->resolver_data.side = 0;
		record->resolver_data.resolver_type = ResolverType::NONE;
		return;
	}
	else if (negTrace.startsolid) {
		record->resolver_data.side = -1;
		record->resolver_data.resolver_type = ResolverType::FREESTAND;
		return;
	}
	else if (posTrace.startsolid) {
		record->resolver_data.side = 1;
		record->resolver_data.resolver_type = ResolverType::FREESTAND;
		return;
	}

	if (negTrace.fraction == 1.f && posTrace.fraction == 1.f) {
		record->resolver_data.side = 0;
		record->resolver_data.resolver_type = ResolverType::NONE;
		return;
	}
	record->resolver_data.side = negTrace.fraction < posTrace.fraction ? -1 : 1;
	record->resolver_data.resolver_type = ResolverType::FREESTAND;
}

void CResolver::Apply(LagRecord* record) {
	if (record->resolver_data.side != 0) {
		float body_yaw = record->resolver_data.max_desync_delta * record->resolver_data.side;
		auto state = record->player->GetAnimstate();

		state->flFootYaw = Math::AngleNormalize(state->flEyeYaw + body_yaw);;
	}
}

float CResolver::GetBackwardYaw(CBasePlayer* player) {
	return Math::AngleFromVectors(Cheat.LocalPlayer->m_vecOrigin(), Cheat.LocalPlayer->m_vecOrigin()).y;
}

void angle_vectors(const Vector& angles, Vector* forward, Vector* right, Vector* up)
{
	auto sin_cos = [](float radian, float* sin, float* cos)
		{
			*sin = std::sin(radian);
			*cos = std::cos(radian);
		};

	float sp, sy, sr, cp, cy, cr;

	sin_cos(M_PI / 180.0f * angles.x, &sp, &cp);
	sin_cos(M_PI / 180.0f * angles.y, &sy, &cy);
	sin_cos(M_PI / 180.0f * angles.z, &sr, &cr);

	if (forward)
	{
		forward->x = cp * cy;
		forward->y = cp * sy;
		forward->z = -sp;
	}

	if (right)
	{
		right->x = -1.0f * sr * sp * cy + -1.0f * cr * -sy;
		right->y = -1.0f * sr * sp * sy + -1.0f * cr * cy;
		right->z = -1.0f * sr * cp;
	}

	if (up)
	{
		up->x = cr * sp * cy + -sr * -sy;
		up->y = cr * sp * sy + -sr * cy;
		up->z = cr * cp;
	}
}


void CResolver::TraceSide(CBasePlayer* player, LagRecord* record)
{
	/* externs */
	Vector src3D, dst3D, forward, right, up, src, dst;
	float back_two, right_two, left_two;
	CGameTrace tr;
	CTraceFilter filter;

	/* angle vectors */
	angle_vectors(Vector(0, GetBackwardYaw(player), 0), &forward, &right, &up);

	/* filtering */
	filter.pSkip = player;
	src3D = player->GetShootPosition();
	dst3D = src3D + (forward * 384);

	/* back engine tracers */
	EngineTrace->TraceRay(Ray_t(src3D, dst3D), MASK_SHOT, &filter, &tr);
	back_two = (tr.endpos - tr.startpos).Length();

	/* right engine tracers */
	EngineTrace->TraceRay(Ray_t(src3D + right * 35, dst3D + right * 35), MASK_SHOT, &filter, &tr);
	right_two = (tr.endpos - tr.startpos).Length();

	/* left engine tracers */
	EngineTrace->TraceRay(Ray_t(src3D - right * 35, dst3D - right * 35), MASK_SHOT, &filter, &tr);
	left_two = (tr.endpos - tr.startpos).Length();


	if (left_two > right_two) {
		record->resolver_data.side = -1;
	}
	else if (right_two > left_two) {
		record->resolver_data.side = 1;
	}
}


void CResolver::Run(CBasePlayer* player, LagRecord* record, std::deque<LagRecord>& records) {
	if (GameRules()->IsFreezePeriod() || player->m_fFlags() & FL_FROZEN)
		return;

	LagRecord* prevRecord = record->prev_record;

	record->resolver_data.max_desync_delta = player->GetMaxDesyncDelta();

	if (!record->m_nChokedTicks || player->m_bIsDefusing()) {
		record->resolver_data.side = 0;
		record->resolver_data.resolver_type = ResolverType::NONE;
		return;
	}

	//record->roll = ResolveRollAnimation(player, prevRecord);

	record->resolver_data.player_state = DetectPlayerState(player, record->animlayers);
	record->resolver_data.antiaim_type = DetectAntiAim(player, records);

	SetupResolverLayers(player, record);

	record->resolver_data.resolver_type = ResolverType::NONE;
	record->resolver_data.delta_center = abs(record->animlayers[6].m_flPlaybackRate - record->resolver_data.animlayers[0][6].m_flPlaybackRate) * 100.f;
	record->resolver_data.delta_positive = abs(record->animlayers[6].m_flPlaybackRate - record->resolver_data.animlayers[1][6].m_flPlaybackRate) * 100.f;
	record->resolver_data.delta_negative = abs(record->animlayers[6].m_flPlaybackRate - record->resolver_data.animlayers[2][6].m_flPlaybackRate) * 100.f;

	

	float flLastDelta = 1000.f;

	if (record->resolver_data.delta_center < flLastDelta) {
		record->resolver_data.resolver_type = ResolverType::NONE;
		record->resolver_data.side = 0;
		flLastDelta = record->resolver_data.delta_center;
	}

	if (record->resolver_data.delta_positive < flLastDelta) {
		record->resolver_data.resolver_type = ResolverType::ANIM;
		record->resolver_data.side = 1;
		flLastDelta = record->resolver_data.delta_positive;
	}

	if (record->resolver_data.delta_negative < flLastDelta) {
		record->resolver_data.resolver_type = ResolverType::ANIM;
		record->resolver_data.side = -1;
		flLastDelta = record->resolver_data.delta_negative;
	}

	float flMaxDelta = max(max(record->resolver_data.delta_center, record->resolver_data.delta_negative), record->resolver_data.delta_positive);

	float eyeYaw = record->m_angEyeAngles.yaw;

	float vel_sqr = player->m_vecVelocity().LengthSqr();
	int bPitchChangedCount = 0;

	if (record->resolver_data.antiaim_type == R_AntiAimType::JITTER && records.size() > 4) {
		
		float first_angle = Math::NormalizeYaw(records.front().m_angEyeAngles.yaw);
		float second_angle = Math::NormalizeYaw((records.begin() + 1)->m_angEyeAngles.yaw);

		float _first_angle = std::sin(DEG2RAD(first_angle));
		float _second_angle = std::sin(DEG2RAD(second_angle));

		float __first_angle = std::sin(DEG2RAD(first_angle));
		float __second_angle = std::sin(DEG2RAD(second_angle));

		float avg_yaw = Math::NormalizeYaw(DEG2RAD(std::atan2f((_first_angle + _second_angle) / 2.f, (__first_angle + __second_angle) / 2.f)));
		float diff = Math::NormalizeYaw(eyeYaw - avg_yaw);

		record->resolver_data.side = diff > 0.f ? 1 : -1;
		record->resolver_data.resolver_type = ResolverType::LOGIC;

	}
	else {
		//if not in R_AntiAimType::JITTER or records are 16 or less, run freestanding detect
		DetectFreestand(player, record, records);
	}
		// pray to allah before shooting :sob:
		if (vel_sqr < 256.f || record->animlayers[ANIMATION_LAYER_MOVEMENT_MOVE].m_flWeight <= 0.f || record->resolver_data.resolver_type == ResolverType::NONE) {
			float flFeetDelta = Math::AngleDiff(Math::AngleNormalize(player->GetAnimstate()->flLastFootYaw), Math::AngleNormalize(player->m_angEyeAngles().yaw));

			if (flFeetDelta > 0.0f)
				record->resolver_data.side = 1;
			else if (flFeetDelta < 0.0f)
				record->resolver_data.side = -1;
			else
				record->resolver_data.side = 0;

			record->resolver_data.resolver_type = ResolverType::OT2ANIM;
}

	auto res_data = &resolver_data[player->EntIndex()];
	float curtime = GetTime();

	if (record->resolver_data.resolver_type != ResolverType::NONE) {
		res_data->last_resolved = curtime;
		res_data->last_side = record->resolver_data.side;
		res_data->res_type_last = record->resolver_data.resolver_type;
	}
	else {
		record->resolver_data.resolver_type = ResolverType::MEMORY;
		record->resolver_data.side = res_data->last_side;
	}

	// if this somehow is still empty pray to allah
	if (record->resolver_data.side == 0) {
		TraceSide(player, record);
	}

	if (record->resolver_data.side != 0)
	{
		if (record->resolver_data.antiaim_type == R_AntiAimType::JITTER && prevRecord)
			player->GetAnimstate()->flFootYaw = std::clamp(player->GetAnimstate()->flFootYaw, player->m_angEyeAngles().yaw - player->GetMaxDesyncDelta(), player->m_angEyeAngles().yaw + player->GetMaxDesyncDelta());
		else
			player->GetAnimstate()->flFootYaw = Math::NormalizeYaw(player->m_angEyeAngles().yaw + (player->GetMaxDesyncDelta() * record->resolver_data.side));
	}

	//Apply(record);
}


void CResolver::OnMiss(CBasePlayer* player, LagRecord* record) {
	auto bf_data = &resolver_data[player->EntIndex()];

	if (bf_data->missed_shots % 3 || bf_data->missed_shots == 0)
		bf_data->brute_side = (record->resolver_data.side == 0) ? -1 : -record->resolver_data.side;
	bf_data->brute_time = GetTime();
	bf_data->missed_shots++;
}

void CResolver::OnHit(CBasePlayer* player, LagRecord* record) {
	auto bf_data = &resolver_data[player->EntIndex()];

	bf_data->brute_side = record->resolver_data.side;
	bf_data->brute_time = GetTime();
	bf_data->missed_shots = 0;
}