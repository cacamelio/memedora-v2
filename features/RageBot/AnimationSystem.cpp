#include "AnimationSystem.h"
#include "LagCompensation.h"
#include "../AntiAim/AntiAim.h"
#include "Resolver.h"
#include "Exploits.h"
#include "../Lua/Bridge/Bridge.h"
#include "../Misc/Prediction.h"
#include "PlayerSimulation.h"

void CAnimationSystem::CorrectLocalMatrix(matrix3x4_t* mat, int size) {
	Utils::MatrixMove(mat, size, sent_abs_origin, Cheat.LocalPlayer->GetAbsOrigin());
}

void FixPvs()
{
	for (int i = 1; i <= ClientState->m_nMaxClients; i++) {
		auto pCurEntity = static_cast<CBasePlayer*>(EntityList->GetClientEntity(i));

		if (pCurEntity == Cheat.LocalPlayer)
			continue;

		if (!pCurEntity
			|| !pCurEntity->IsPlayer()
			|| pCurEntity->EntIndex() == EngineClient->GetLocalPlayer())
			continue;

		*reinterpret_cast<int*>(reinterpret_cast<uintptr_t>(pCurEntity) + 0xA30) = GlobalVars->framecount;
		*reinterpret_cast<int*>(reinterpret_cast<uintptr_t>(pCurEntity) + 0xA28) = 0;
	}
}

void FixLegMovement(AnimationLayer* server_layers) {
	if (config.antiaim.misc.leg_movement->get() != 1 && !(config.ragebot.aimbot.peek_assist->get() && config.ragebot.aimbot.peek_assist_keybind->get()))
		return;

	if (!(Cheat.LocalPlayer->m_fFlags() & FL_ONGROUND))
		return;

	if (Cheat.LocalPlayer->m_vecVelocity().LengthSqr() < 4096)
		return;

	CCSGOPlayerAnimationState* animstate = Cheat.LocalPlayer->GetAnimstate();

	float delta = Math::AngleDiff(ctx.cmd->viewangles.yaw, ctx.leg_slide_angle.yaw);
	float moveYaw = Math::AngleDiff(Math::VectorAngles(Cheat.LocalPlayer->m_vecVelocity()).yaw, ctx.cmd->viewangles.yaw);

	Cheat.LocalPlayer->m_flPoseParameter()[STRAFE_YAW] = Math::AngleToPositive(Math::AngleNormalize(moveYaw + delta)) / 360.f;

	AnimationLayer* layers = Cheat.LocalPlayer->GetAnimlayers();

	if (server_layers[ANIMATION_LAYER_MOVEMENT_STRAFECHANGE].m_flWeight > layers[ANIMATION_LAYER_MOVEMENT_STRAFECHANGE].m_flWeight)
		layers[ANIMATION_LAYER_MOVEMENT_STRAFECHANGE].m_flWeight = server_layers[ANIMATION_LAYER_MOVEMENT_STRAFECHANGE].m_flWeight;
}

void CAnimationSystem::UpdateLocalAnimations(CUserCmd* cmd) {
	if (local_anims.command_number == cmd->command_number)
		return;

	local_anims.command_number = cmd->command_number;

	CCSGOPlayerAnimationState* animstate = Cheat.LocalPlayer->GetAnimstate();
	AnimationLayer* animlayers = Cheat.LocalPlayer->GetAnimlayers();

	AnimationLayer animlayers_backup[13];
	float curtimeBackup = GlobalVars->curtime;
	float frametimeBackup = GlobalVars->frametime;
	memcpy(animlayers_backup, animlayers, sizeof(AnimationLayer) * 13);

	auto tb_info = Exploits->GetTickbaseInfo(cmd->command_number);

	GlobalVars->curtime = TICKS_TO_TIME(Cheat.LocalPlayer->m_nTickBase());

	LUA_CALL_HOOK(LUA_PRE_ANIMUPDATE, Cheat.LocalPlayer);

	bool bSendPacket = tb_info->sent;

	QAngle vangle = cmd->viewangles;
	if (bSendPacket && ctx.force_shot_angle) {
		vangle = ctx.shot_angles;
		ctx.force_shot_angle = false;
	}

	animstate->flLastUpdateTime = local_anims.last_update;
	animstate->ForceUpdate();
	animstate->Update(vangle);
	animstate->bLanding = animlayers[ANIMATION_LAYER_MOVEMENT_LAND_OR_CLIMB].m_flWeight > 0.f && animstate->bOnGround; // fuck valve broken code that sets bLanding to false

	if (bSendPacket && !Exploits->IsHidingShot(cmd) && animstate->nLastUpdateFrame == GlobalVars->framecount) {
		FixLegMovement(animlayers_backup);

		sent_abs_origin = Cheat.LocalPlayer->GetAbsOrigin();
		Cheat.LocalPlayer->SetAbsAngles(QAngle(0.f, animstate->flFootYaw));

		LUA_CALL_HOOK(LUA_POST_ANIMUPDATE, Cheat.LocalPlayer);

		QAngle backup_eye_angles = Cheat.LocalPlayer->m_angEyeAngles();
		QAngle backup_render_angles = Cheat.LocalPlayer->v_angle();
		Cheat.LocalPlayer->v_angle() = Cheat.LocalPlayer->m_angEyeAngles() = vangle;

		Cheat.LocalPlayer->m_BoneAccessor().m_ReadableBones = 0;
		Cheat.LocalPlayer->m_BoneAccessor().m_WritableBones = 0;

		Cheat.LocalPlayer->m_nOcclusionFrame() = 0;
		Cheat.LocalPlayer->m_nOcclusionFlags() = 0;

		BuildMatrix(Cheat.LocalPlayer, local_matrix, 128, BONE_USED_BY_ANYTHING, nullptr);
		Cheat.LocalPlayer->v_angle() = backup_render_angles;
		Cheat.LocalPlayer->m_angEyeAngles() = backup_eye_angles;
	}

	memcpy(local_anims.layers, animlayers, sizeof(AnimationLayer) * 13);

	local_anims.last_update = GlobalVars->curtime;

	GlobalVars->curtime = curtimeBackup;
	memcpy(animlayers, animlayers_backup, sizeof(AnimationLayer) * 13);
}

void CAnimationSystem::UpdatePredictionAnimation() {
	CCSGOPlayerAnimationState* animstate = Cheat.LocalPlayer->GetAnimstate();

	float curtime_backup = GlobalVars->curtime;
	std::array<float, 24> poseparam_backup = Cheat.LocalPlayer->m_flPoseParameter();
	AnimationLayer animlayer_backup[13];

	memcpy(animlayer_backup, Cheat.LocalPlayer->GetAnimlayers(), sizeof(AnimationLayer) * 13);
	GlobalVars->curtime = TICKS_TO_TIME(Cheat.LocalPlayer->m_nTickBase());

	Cheat.LocalPlayer->m_flPoseParameter()[12] = (ctx.cmd->viewangles.pitch + 90.f) / 180.f;
	Cheat.LocalPlayer->SetAbsAngles(QAngle(0, animstate->flFootYaw));

	BuildMatrix(Cheat.LocalPlayer, prediction_matrix, 128, BONE_USED_BY_HITBOX, local_anims.layers);

	Cheat.LocalPlayer->m_flPoseParameter() = poseparam_backup;
	memcpy(Cheat.LocalPlayer->GetAnimlayers(), animlayer_backup, sizeof(AnimationLayer) * 13);
	GlobalVars->curtime = curtime_backup;
}

void CAnimationSystem::FrameStageNotify(EClientFrameStage stage) {
	for (int i = 0; i < ClientState->m_nMaxClients; ++i) {
		CBasePlayer* player = reinterpret_cast<CBasePlayer*>(EntityList->GetClientEntity(i));

		auto e = player;

		auto& records = LagCompensation->lag_records[i];

		if (e == Cheat.LocalPlayer || !e->Valid(true, true))
			continue;

		if (!e->IsAlive())
			continue;


		switch (stage)
		{
		case FRAME_NET_UPDATE_POSTDATAUPDATE_END:
			if (player && player != Cheat.LocalPlayer) {
				DisableInterpolationFlags(player);
				SetInterpolationFlags(player);
			}
			break;
		case FRAME_NET_UPDATE_END:

			break;
		case FRAME_RENDER_START:
			FixPvs();
			break;
		default:
			break;
		}
	}
}
//port interpolation and use this!!!! cuz this is absolutely better than whatever tf we usin rn
//for rn i made it work without it but in the future yk what to do :P
void CAnimationSystem::BuildMatrix2(CBasePlayer* player, matrix3x4_t* boneToWorld, int maxBones, int mask, AnimationLayer* animlayers) {

	memcpy(player->GetAnimlayers(), animlayers, sizeof(AnimationLayer) * 13);

	float curtime = GlobalVars->curtime;
	float realtime = GlobalVars->realtime;
	float absoluteframetime = GlobalVars->absoluteframetime;
	float frametime = GlobalVars->frametime;
	float framecount = GlobalVars->framecount;
	float tickcount = GlobalVars->tickcount;
	float interpolation_amount = GlobalVars->interpolation_amount;

	static auto r_jiggle_bones = CVar->FindVar("r_jiggle_bones");
	auto r_jiggle_bones_backup = r_jiggle_bones->GetInt();

	bool backupMaintainSequenceTransitions = player->m_bMaintainSequenceTransitions();
	int backupEffects = player->m_fEffects();
	const auto backup_occlusion_flags = player->m_nOcclusionFlags();
	const auto backup_occlusion_mask = player->m_nOcclusionMask();
	auto m_nLastSkipFramecount = player->m_nLastSkipFramecount();
	auto m_nClientEffects = player->m_nClientEffects();
	auto GetAbsOrigin = player->GetAbsOrigin();

	//int nSimulationTick = TIME_TO_TICKS(record->m_flSimulationTime);
	//GlobalVars->curtime = record->m_flSimulationTime;
	//GlobalVars->realtime = record->m_flSimulationTime;
	//GlobalVars->frametime = GlobalVars->interval_per_tick;
	//GlobalVars->absoluteframetime = GlobalVars->interval_per_tick;
	//GlobalVars->tickcount = nSimulationTick;
	//GlobalVars->framecount = INT_MAX; /* ShouldSkipAnimationFrame fix */
	//GlobalVars->interpolation_amount = 0.0f;

	player->InvalidateBoneCache();

	r_jiggle_bones->SetInt(0);

	*(uint8_t*)((uintptr_t)this + 0x274) |= FL_ONGROUND;

	player->m_fEffects() |= EF_NOINTERP;
	player->m_bMaintainSequenceTransitions() = false;

	player->m_nClientEffects() |= 2;
	player->m_nOcclusionFlags() = -1;
	player->m_nOcclusionMask() &= ~2;
	player->m_nLastSkipFramecount() = 0;

	player->m_iMostRecentModelBoneCounter() = 0;
	player->m_flLastBoneSetupTime() = -FLT_MAX;

	/*if (boneToWorld == Interpolate->interpolate_data[player->EntIndex()].original_matrix)
		player->SetAbsOrigin(record->m_vecOrigin);*/

	hook_info.setup_bones = true;
	player->SetupBones(boneToWorld, MAXSTUDIOBONES, mask, player->m_flSimulationTime());
	hook_info.setup_bones = false;

	player->m_fEffects() = backupEffects;
	player->m_bMaintainSequenceTransitions() = backupMaintainSequenceTransitions;
	r_jiggle_bones->SetInt(r_jiggle_bones_backup);

	player->m_nClientEffects() = m_nClientEffects;
	player->m_nOcclusionFlags() = backup_occlusion_flags;
	player->m_nOcclusionMask() = backup_occlusion_mask;
	player->m_nLastSkipFramecount() = m_nLastSkipFramecount;
	player->SetAbsOrigin(GetAbsOrigin);

	std::memcpy(player->GetAnimlayers(), animlayers, sizeof(AnimationLayer) * ANIMATION_LAYER_COUNT);

	GlobalVars->curtime = curtime;
	GlobalVars->realtime = realtime;
	GlobalVars->absoluteframetime = absoluteframetime;
	GlobalVars->frametime = frametime;
	GlobalVars->framecount = framecount;
	GlobalVars->tickcount = tickcount;
	GlobalVars->interpolation_amount = interpolation_amount;
}

void CAnimationSystem::BuildMatrix(CBasePlayer* player, matrix3x4_t* boneToWorld, int maxBones, int mask, AnimationLayer* animlayers) {

	player->InvalidateBoneCache();

	if (animlayers != nullptr)
		memcpy(player->GetAnimlayers(), animlayers, sizeof(AnimationLayer) * 13);

	bool backupMaintainSequenceTransitions = player->m_bMaintainSequenceTransitions();
	int backupEffects = player->m_fEffects();

	player->m_fEffects() |= EF_NOINTERP; // Disable interp
	player->m_bMaintainSequenceTransitions() = false; // uhhhh, idk

	hook_info.setup_bones = true;
	player->SetupBones(boneToWorld, maxBones, mask, Cheat.LocalPlayer == player ? GlobalVars->curtime : player->m_flSimulationTime());
	hook_info.setup_bones = false;

	player->m_fEffects() = backupEffects;
	player->m_bMaintainSequenceTransitions() = backupMaintainSequenceTransitions;
}


void CAnimationSystem::DisableInterpolationFlags(CBasePlayer* player) {
	auto& var_mapping = player->m_VarMapping();

	for (int i = 0; i < var_mapping.m_nInterpolatedEntries; ++i)
		var_mapping.m_Entries[i].m_bNeedsToInterpolate = false;
}

void CAnimationSystem::SetInterpolationFlags(CBasePlayer* pEntity)
{
	if (!pEntity || !pEntity->IsAlive() || pEntity->m_bGunGameImmunity() || pEntity->m_bDormant() || Cheat.LocalPlayer == pEntity)
		return;

	void* m_VarMap = *(void**)((DWORD)(pEntity)+0x24);
	if (!m_VarMap)
		return;
	auto v27 = *(DWORD*)((DWORD)(pEntity)+0x24);
	*(short*)(v27 + 0xE) = 0;
	*(DWORD*)(*(DWORD*)(v27 + 0x14) + 0x24) = 0;
	auto v29 = *(DWORD*)((DWORD)(pEntity)+0x24);
	*(short*)(v29 + 0x1A) = 0;
	*(DWORD*)(*(DWORD*)(v29 + 0x20) + 0x24) = 0;
	auto v30 = *(DWORD*)((DWORD)(pEntity)+0x24);
	*(short*)(v30 + 0x26) = 0;
	*(DWORD*)(*(DWORD*)(v30 + 0x2C) + 0x24) = 0;
	auto v31 = *(DWORD*)((DWORD)(pEntity)+0x24);
	*(short*)(v31 + 0x32) = 0;
	*(DWORD*)(*(DWORD*)(v31 + 0x38) + 0x24) = 0;

	*(float*)(*(DWORD*)((DWORD)(m_VarMap)+0x8) + 0x24) = GlobalVars->interval_per_tick * 1.5f;
	*(float*)(*(DWORD*)((DWORD)(m_VarMap)+0x44) + 0x24) = GlobalVars->interval_per_tick * 1.5f;

}

void CAnimationSystem::UpdateClientSideAnimations(CBasePlayer* pEntity, LagRecord* pRecord)
{
	CCSGOPlayerAnimationState* pState = pEntity->GetAnimstate();

	pState->nLastUpdateFrame = 0;
	if (pState->flLastUpdateTime == GlobalVars->curtime)
		pState->flLastUpdateTime = GlobalVars->curtime + GlobalVars->interval_per_tick;

	pState->pEntity = pEntity;

	for (int iLayer = 0; iLayer < ANIMATION_LAYER_COUNT; iLayer++) {
		AnimationLayer* pLayer = &pEntity->GetAnimlayers()[iLayer];
		if (!pLayer)
			continue;

		pLayer->m_pOwner = pEntity;
	}

	bool bClientSideAnimation = pEntity->m_bClientSideAnimation();
	pEntity->m_bClientSideAnimation() = true;

	pEntity->UpdateClientSideAnimation();

	pEntity->m_bClientSideAnimation() = bClientSideAnimation;
	pEntity->InvalidatePhysicsRecursive(ANIMATION_CHANGED | ANGLES_CHANGED | POSITION_CHANGED);
}
/*
void CAnimationSystem::UpdateAnimations(CBasePlayer* player, LagRecord* record, std::deque<LagRecord>& records) {
	CCSGOPlayerAnimationState* animstate = player->GetAnimstate();
	const int idx = player->EntIndex();

	if (!animstate || animstate->pEntity != player)
		return;

	record->player = player;
	record->m_vecAbsOrigin = player->m_vecOrigin();

	// Handle shooting
	if (player->GetActiveWeapon()) {
		if (player->GetActiveWeapon()->m_fLastShotTime() <= player->m_flSimulationTime()) {
			if (player->GetActiveWeapon()->m_fLastShotTime() > player->m_flOldSimulationTime()) {
				record->shooting = true;
			}
		}
	}

	// Backup original data
	auto backupRealtime = GlobalVars->realtime;
	auto backupCurtime = GlobalVars->curtime;
	auto backupFrametime = GlobalVars->frametime;
	auto backupAbsFrametime = GlobalVars->absoluteframetime;
	auto backupInterp = GlobalVars->interpolation_amount;
	auto backupTickcount = GlobalVars->tickcount;
	auto backupFramecount = GlobalVars->framecount;
	auto backupAbsOrigin = player->GetAbsOrigin();
	auto backupAbsVelocity = player->m_vecAbsVelocity();
	auto backupLBY = player->m_flLowerBodyYawTarget();
	auto nOcclusionMask = player->m_nOcclusionFlags();
	auto nOcclusionFrame = player->m_nOcclusionFrame();
	auto backupAbsAngles = player->GetAbsAngles();
	auto backupiEFlags = player->m_iEFlags();

	// Set up global variables for simulation
	GlobalVars->realtime = player->m_flSimulationTime();
	GlobalVars->curtime = player->m_flSimulationTime();
	GlobalVars->frametime = GlobalVars->interval_per_tick;
	GlobalVars->absoluteframetime = GlobalVars->interval_per_tick;
	GlobalVars->interpolation_amount = 0.f;
	GlobalVars->tickcount = TIME_TO_TICKS(player->m_flSimulationTime());
	GlobalVars->framecount = TIME_TO_TICKS(player->m_flSimulationTime());

	// Setup collisions
	ICollideable* m_Collideable = player->GetCollideable();
	if (m_Collideable) {
		player->UpdateCollisionBounds();
		record->m_vecMins = m_Collideable->OBBMins();
		record->m_vecMaxs = m_Collideable->OBBMaxs();
	}

	memcpy(record->animlayers, player->GetAnimlayers(), sizeof(AnimationLayer) * 13);

	// Simulate the player's activity (jump, land, etc.)
	if (record->prev_record) {
		PlayerSimulation->SimulatePlayerActivity(player, record, record->prev_record);
	}

	// Handle velocity and player state
	record->m_vecVelocity = PlayerSimulation->DeterminePlayerVelocity(player, record, record->prev_record, animstate);

	unupdated_animstate[idx] = *animstate;

	auto pose_params = player->m_flPoseParameter();

	player->SetAbsVelocity(player->m_vecVelocity());
	player->SetAbsOrigin(player->m_vecOrigin());

	player->m_BoneAccessor().m_ReadableBones = 0;
	player->m_BoneAccessor().m_WritableBones = 0;

	player->m_nOcclusionFrame() = 0;
	player->m_nOcclusionFlags() = 0;

	// Handle shooting or activity sequences
	if (record->shooting) {
		PlayerSimulation->HandleShooting(player, record, animstate);
	}

	// Update player's animation state based on simulation ticks
	if (record->m_nSimulationTicks > 1 && record->prev_record) {
		PlayerSimulation->SimulatePlayerInTicks(player, record, animstate, record->prev_record);
	}

	// Update client-side animations
	if (player->IsEnemy()) {
		Resolver->Run(player, record, records);

		*animstate = unupdated_animstate[idx];
		memcpy(player->GetAnimlayers(), record->animlayers, sizeof(AnimationLayer) * 13);

		Resolver->Apply(record);
		UpdateClientSideAnimations(player, record);
		//player->UpdateClientSideAnimation();

		if (player->m_bDormant()) {
			PlayerSimulation->HandleDormancyLeaving(player, record, animstate);
		}
	}
	else {
		UpdateClientSideAnimations(player, record);
		//player->UpdateClientSideAnimation();
	}

	// Post-animation processing
	record->animlayers[12].m_flWeight = 0.f;

	hook_info.disable_clamp_bones = true;
	BuildMatrix(player, record->aim_matrix, 128, BONE_USED_BY_ANYTHING, record->animlayers);
	hook_info.disable_clamp_bones = false;

	interpolate_data_t* lerp_data = &interpolate_data[idx];
	lerp_data->net_origin = player->m_vecOrigin();

	memcpy(record->bone_matrix, record->aim_matrix, sizeof(matrix3x4_t) * 128);
	player->ClampBonesInBBox(record->bone_matrix, BONE_USED_BY_ANYTHING);
	memcpy(lerp_data->original_matrix, record->bone_matrix, sizeof(matrix3x4_t) * 128);

	record->bone_matrix_filled = true;

	if (player->IsEnemy()) {
		float deltaOriginal = Math::AngleDiff(animstate->flEyeYaw, animstate->flFootYaw);
		float eyeYawNew = Math::AngleNormalize(animstate->flEyeYaw + deltaOriginal);
		player->SetAbsAngles(QAngle(0, eyeYawNew, 0));
		//	player->m_flPoseParameter()[BODY_YAW] = 1.f - player->m_flPoseParameter()[BODY_YAW]; 

		hook_info.disable_clamp_bones = true;
		BuildMatrix(player, record->opposite_matrix, 128, BONE_USED_BY_ANYTHING, record->animlayers);
		hook_info.disable_clamp_bones = false;

		if (config.ragebot.aimbot.show_aimpoints->get())
			DebugOverlay->AddBoxOverlay(player->GetHitboxCenter(HITBOX_HEAD, record->opposite_matrix), Vector(-1, -1, -1), Vector(1, 1, 1), QAngle(), 12, 255, 12, 160, 0.1f);
	}

	// Restore the player and global variables
	player->m_nOcclusionFrame() = nOcclusionFrame;
	player->m_nOcclusionFlags() = nOcclusionMask;
	player->m_iEFlags() = backupiEFlags;
	player->SetAbsOrigin(backupAbsOrigin);
	player->m_vecAbsVelocity() = backupAbsVelocity;
	player->SetAbsAngles(backupAbsAngles);
	player->m_flLowerBodyYawTarget() = backupLBY;

	GlobalVars->realtime = backupRealtime;
	GlobalVars->curtime = backupCurtime;
	GlobalVars->frametime = backupFrametime;
	GlobalVars->absoluteframetime = backupAbsFrametime;
	GlobalVars->interpolation_amount = backupInterp;
	GlobalVars->tickcount = backupTickcount;
	GlobalVars->framecount = backupFramecount;

	player->SetAbsAngles(backupAbsAngles);
	player->m_flLowerBodyYawTarget() = backupLBY;
	memcpy(player->GetAnimlayers(), record->animlayers, sizeof(AnimationLayer) * 13);
	memcpy(player->GetCachedBoneData().Base(), record->bone_matrix, sizeof(matrix3x4_t) * player->GetCachedBoneData().Count());
	player->m_flPoseParameter() = pose_params;

	return player->InvalidatePhysicsRecursive(ANIMATION_CHANGED | ANGLES_CHANGED);
}*/



void CAnimationSystem::UpdateAnimations(CBasePlayer* player, LagRecord* record, std::deque<LagRecord>& records) {
	CCSGOPlayerAnimationState* animstate = player->GetAnimstate();
	const int idx = player->EntIndex();

	if (!animstate || animstate->pEntity != player)
		return;

	record->player = player;
	record->m_vecAbsOrigin = player->m_vecOrigin();

	if (player->GetActiveWeapon())
		if (player->GetActiveWeapon()->m_fLastShotTime() <= player->m_flSimulationTime())
			if (player->GetActiveWeapon()->m_fLastShotTime() > player->m_flOldSimulationTime())
				record->shooting = true;

	auto backupRealtime = GlobalVars->realtime;
	auto backupCurtime = GlobalVars->curtime;
	auto backupFrametime = GlobalVars->frametime;
	auto backupAbsFrametime = GlobalVars->absoluteframetime;
	auto backupInterp = GlobalVars->interpolation_amount;
	auto backupTickcount = GlobalVars->tickcount;
	auto backupFramecount = GlobalVars->framecount;
	auto backupAbsOrigin = player->GetAbsOrigin();
	auto backupAbsVelocity = player->m_vecAbsVelocity();
	auto backupLBY = player->m_flLowerBodyYawTarget();
	auto nOcclusionMask = player->m_nOcclusionFlags();
	auto nOcclusionFrame = player->m_nOcclusionFrame();
	auto backupAbsAngles = player->GetAbsAngles();
	auto backupiEFlags = player->m_iEFlags();

	GlobalVars->realtime = player->m_flSimulationTime();
	GlobalVars->curtime = player->m_flSimulationTime();
	GlobalVars->frametime = GlobalVars->interval_per_tick;
	GlobalVars->absoluteframetime = GlobalVars->interval_per_tick;
	GlobalVars->interpolation_amount = 0.f;
	GlobalVars->tickcount = TIME_TO_TICKS(player->m_flSimulationTime());
	GlobalVars->framecount = TIME_TO_TICKS(player->m_flSimulationTime());

	memcpy(record->animlayers, player->GetAnimlayers(), 13 * sizeof(AnimationLayer));

	if (record->prev_record) {
		animstate->flMoveWeight = record->prev_record->animlayers[ANIMATION_LAYER_MOVEMENT_MOVE].m_flWeight;
		animstate->flPrimaryCycle = record->prev_record->animlayers[ANIMATION_LAYER_MOVEMENT_MOVE].m_flCycle;
		animstate->flAccelerationWeight = record->prev_record->animlayers[ANIMATION_LAYER_MOVEMENT_STRAFECHANGE].m_flWeight;
		animstate->flDurationInAir = 0.f;

		float server_time_diff = record->m_flServerTime - record->prev_record->m_flServerTime;
		float sim_time_diff = record->m_flSimulationTime - record->prev_record->m_flSimulationTime;
		float time_diff = 0.f;

		if (sim_time_diff < 0.f || abs(sim_time_diff - server_time_diff) > TICKS_TO_TIME(4)) // shifting tickbase
			time_diff = server_time_diff;
		else
			time_diff = sim_time_diff;

		if (time_diff <= GlobalVars->interval_per_tick)
			time_diff = GlobalVars->interval_per_tick;

		record->m_nChokedTicks = std::clamp(TIME_TO_TICKS(time_diff) - 1, 0, 14);

		Vector origin_diff = player->m_vecOrigin() - record->prev_record->m_vecOrigin;

		player->m_vecVelocity() = origin_diff / time_diff;

		if (player->m_fFlags() & FL_ONGROUND) {
			player->m_vecVelocity().z = 0.f;

			float max_speed = 260.f;

			auto weapon = player->GetActiveWeapon();
			CCSWeaponData* weapon_info = nullptr;

			if (weapon)
				weapon_info = weapon->GetWeaponInfo();

			if (weapon_info)
				max_speed = player->m_bIsScoped() ? weapon_info->flMaxSpeedAlt : weapon_info->flMaxSpeed;

			float vel_length = player->m_vecVelocity().Q_Length();
			if (vel_length > max_speed)
				player->m_vecVelocity() *= max_speed / vel_length;

			float anim_speed = 0.f;

			if (record->prev_record->m_fFlags & FL_ONGROUND
				&& record->animlayers[11].m_flWeight > 0.f
				&& record->animlayers[11].m_flWeight < 1.f
				&& record->animlayers[11].m_flPlaybackRate == record->prev_record->animlayers[11].m_flPlaybackRate) {
				auto anim_modifier = 0.35f * (1.f - record->animlayers[11].m_flWeight);
				if (anim_modifier > 0.f && anim_modifier < 1.f) {
					float vel_mod = anim_modifier + 0.55f;
					if (vel_mod < 0.9f || vel_length < vel_mod * max_speed)
						anim_speed = max_speed * vel_mod;
				}
			}

			if (anim_speed > 0.f)
				player->m_vecVelocity() *= anim_speed / player->m_vecVelocity().Q_Length();

			if (record->animlayers[ANIMATION_LAYER_MOVEMENT_MOVE].m_flWeight <= 0.f)
				player->m_vecVelocity() = Vector(0, 0, 0);
		}
		else {
			float last_vel = record->prev_record->m_vecVelocity.LengthSqr();
			if (last_vel > (100.f * 100.f) && last_vel * 16.f < player->m_vecVelocity().LengthSqr()) // we teleported
				player->m_vecVelocity() *= 0.22f; // 3/14 or 2/14 should be more correct

			animstate->flDurationInAir = record->prev_record->animlayers[ANIMATION_LAYER_MOVEMENT_JUMP_OR_FALL].m_flCycle / record->prev_record->animlayers[ANIMATION_LAYER_MOVEMENT_JUMP_OR_FALL].m_flPlaybackRate;
		}
	}

	if (animstate->nLastUpdateFrame >= GlobalVars->framecount)
		animstate->nLastUpdateFrame = GlobalVars->framecount - 1;

	unupdated_animstate[idx] = *animstate;

	auto pose_params = player->m_flPoseParameter();

	player->SetAbsVelocity(player->m_vecVelocity());
	player->SetAbsOrigin(player->m_vecOrigin());

	player->m_BoneAccessor().m_ReadableBones = 0;
	player->m_BoneAccessor().m_WritableBones = 0;

	player->m_nOcclusionFrame() = 0;
	player->m_nOcclusionFlags() = 0;

	if (player->IsEnemy()) {
		//int32_t i = Resolver->DoResolver(player, record,record->prev_record, records, 1337);

		*animstate = unupdated_animstate[idx];
		memcpy(player->GetAnimlayers(), record->animlayers, sizeof(AnimationLayer) * 13);

		Resolver->Run(player, record, records);
		player->UpdateClientSideAnimation();
	}
	else {
		player->UpdateClientSideAnimation();
	}

	record->animlayers[12].m_flWeight = 0.f;

	hook_info.disable_clamp_bones = true;
	BuildMatrix2(player, record->aim_matrix, 128, BONE_USED_BY_ANYTHING, record->animlayers);
	hook_info.disable_clamp_bones = false;

	interpolate_data_t* lerp_data = &interpolate_data[idx];
	lerp_data->net_origin = player->m_vecOrigin();

	memcpy(record->bone_matrix, record->aim_matrix, sizeof(matrix3x4_t) * 128);
	player->ClampBonesInBBox(record->bone_matrix, BONE_USED_BY_ANYTHING);
	memcpy(lerp_data->original_matrix, record->bone_matrix, sizeof(matrix3x4_t) * 128);

	record->bone_matrix_filled = true;

	if (player->IsEnemy() && record->prev_record) {

		float eyeYawNew = Math::AngleNormalize(record->prev_record->player->GetAnimstate()->flEyeYaw);
		player->SetAbsAngles(QAngle(0, eyeYawNew, 0));
		//player->m_flPoseParameter()[BODY_YAW] = 1.f - player->m_flPoseParameter()[BODY_YAW]; // opposite side

		hook_info.disable_clamp_bones = true;
		BuildMatrix2(player, record->opposite_matrix, 128, BONE_USED_BY_HITBOX, record->animlayers);
		hook_info.disable_clamp_bones = false;

		//	if (config.ragebot.aimbot.show_aimpoints->get())
		//		DebugOverlay->AddBoxOverlay(player->GetHitboxCenter(HITBOX_HEAD, record->opposite_matrix), Vector(-1, -1, -1), Vector(1, 1, 1), QAngle(), 12, 255, 12, 160, 0.1f);
	}

	player->m_nOcclusionFrame() = nOcclusionFrame;
	player->m_nOcclusionFlags() = nOcclusionMask;
	player->m_iEFlags() = backupiEFlags;

	player->SetAbsOrigin(backupAbsOrigin);
	player->m_vecAbsVelocity() = backupAbsVelocity;

	GlobalVars->realtime = backupRealtime;
	GlobalVars->curtime = backupCurtime;
	GlobalVars->frametime = backupFrametime;
	GlobalVars->absoluteframetime = backupAbsFrametime;
	GlobalVars->interpolation_amount = backupInterp;
	GlobalVars->tickcount = backupTickcount;
	GlobalVars->framecount = backupFramecount;

	player->SetAbsAngles(backupAbsAngles);
	player->m_flLowerBodyYawTarget() = backupLBY;
	memcpy(player->GetAnimlayers(), record->animlayers, sizeof(AnimationLayer) * 13);
	memcpy(player->GetCachedBoneData().Base(), record->bone_matrix, sizeof(matrix3x4_t) * player->GetCachedBoneData().Count());
	player->m_flPoseParameter() = pose_params;
}

Vector CAnimationSystem::GetInterpolated(CBasePlayer* player) {
	return interpolate_data[player->EntIndex()].origin;
}

void CAnimationSystem::RunInterpolation() {
	if (!Cheat.InGame)
		return;

	for (int i = 0; i < 64; i++) {
		CBasePlayer* player = reinterpret_cast<CBasePlayer*>(EntityList->GetClientEntity(i));

		if (!player || player == Cheat.LocalPlayer || !player->IsAlive() || player->m_bDormant())
			continue;

		interpolate_data_t* data = &interpolate_data[i];

		if ((data->net_origin - data->origin).LengthSqr() > 8192) {
			data->origin = data->net_origin;
			data->valid = false;
			continue;
		}

		if (!data->valid)
			data->origin = data->net_origin;

		float lerp_amt = 24.f;

		if (Cheat.LocalPlayer && Cheat.LocalPlayer->IsAlive() && player->IsEnemy())
			lerp_amt = 34.f; // speed up interpolation

		data->valid = true;
		data->origin += (data->net_origin - data->origin) * std::clamp(GlobalVars->frametime * lerp_amt, 0.f, 0.8f);
	}
}

void CAnimationSystem::InterpolateModel(CBasePlayer* player, matrix3x4_t* matrix) {
	if (player == Cheat.LocalPlayer)
		return;

	interpolate_data_t* data = &interpolate_data[player->EntIndex()];

	if (!data->valid)
		return;

	Utils::MatrixMove(data->original_matrix, matrix, player->GetCachedBoneData().Count(), data->net_origin, data->origin);
}

void CAnimationSystem::ResetInterpolation() {
	for (int i = 0; i < 64; i++)
		interpolate_data[i].valid = false;
}

void CAnimationSystem::InvalidateInterpolation(int i) {
	interpolate_data[i].valid = false;
}

CAnimationSystem* AnimationSystem = new CAnimationSystem;