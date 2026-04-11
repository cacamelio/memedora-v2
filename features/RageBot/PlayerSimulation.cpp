//#include "PlayerSimulation.h"
//#include "AnimationSystem.h"
//#include "LagCompensation.h"
//#include "../AntiAim/AntiAim.h"
//#include "Resolver.h"
//#include "Exploits.h"
//#include "../Lua/Bridge/Bridge.h"
//#include "../Misc/Prediction.h"
//
//void CPlayerSimulation::SimulatePlayerActivity(CBasePlayer* pPlayer, LagRecord* m_LagRecord, LagRecord* m_PrevRecord)
//{
//	/* Get animation layers */
//	const AnimationLayer* m_JumpingLayer = &m_LagRecord->animlayers[ANIMATION_LAYER_MOVEMENT_JUMP_OR_FALL];
//	const AnimationLayer* m_LandingLayer = &m_LagRecord->animlayers[ANIMATION_LAYER_MOVEMENT_LAND_OR_CLIMB];
//	const AnimationLayer* m_PrevJumpingLayer = &m_PrevRecord->animlayers[ANIMATION_LAYER_MOVEMENT_JUMP_OR_FALL];
//	const AnimationLayer* m_PrevLandingLayer = &m_PrevRecord->animlayers[ANIMATION_LAYER_MOVEMENT_LAND_OR_CLIMB];
//
//	/* Detect jump/land, collect its data, rebuild time in air */
//	const int nJumpingActivity = pPlayer->SequenceActivity(m_JumpingLayer->m_nSequence);
//	const int nLandingActivity = pPlayer->SequenceActivity(m_LandingLayer->m_nSequence);
//
//	/* Collect jump data */
//	if (nJumpingActivity == ACT_CSGO_JUMP)
//	{
//		/* check duration bounds */
//		if (m_JumpingLayer->m_flWeight > 0.0f && m_JumpingLayer->m_flPlaybackRate > 0.0f)
//		{
//			/* check cycle changed */
//			if (m_JumpingLayer->m_flCycle < m_PrevJumpingLayer->m_flCycle)
//			{
//				m_LagRecord->m_flDurationInAir = m_JumpingLayer->m_flCycle / m_JumpingLayer->m_flPlaybackRate;
//				if (m_LagRecord->m_flDurationInAir > 0.0f)
//				{
//					m_LagRecord->m_nActivityTick = TIME_TO_TICKS(m_LagRecord->m_flSimulationTime - m_LagRecord->m_flDurationInAir) + 1;
//					m_LagRecord->m_nActivityType = EPlayerActivity::Jump;
//				}
//			}
//		}
//	}
//
//	/* Collect land data */
//	if (nLandingActivity == ACT_CSGO_LAND_LIGHT || nLandingActivity == ACT_CSGO_LAND_HEAVY)
//	{
//		/* weight changing everytime on activity switch in this layer */
//		if (m_LandingLayer->m_flWeight > 0.0f && m_PrevLandingLayer->m_flWeight <= 0.0f)
//		{
//			/* check cycle changed */
//			if (m_LandingLayer->m_flCycle > m_PrevLandingLayer->m_flCycle)
//			{
//				float flLandDuration = m_LandingLayer->m_flCycle / m_LandingLayer->m_flPlaybackRate;
//				if (flLandDuration > 0.0f)
//				{
//					m_LagRecord->m_nActivityTick = TIME_TO_TICKS(m_LagRecord->m_flSimulationTime - flLandDuration) + 1;
//					m_LagRecord->m_nActivityType = EPlayerActivity::Land;
//
//					/* Determine duration in air */
//					float flDurationInAir = (m_JumpingLayer->m_flCycle - m_LandingLayer->m_flCycle);
//					if (flDurationInAir < 0.0f)
//						flDurationInAir += 1.0f;
//
//					/* Set time in air */
//					m_LagRecord->m_flDurationInAir = flDurationInAir / m_JumpingLayer->m_flPlaybackRate;
//				}
//			}
//		}
//	}
//}
//
//Vector CPlayerSimulation::DeterminePlayerVelocity(CBasePlayer* pPlayer, LagRecord* m_LagRecord, LagRecord* m_PrevRecord, CCSGOPlayerAnimationState* m_AnimationState)
//{
//	/* Prepare data once */
//	if (!m_PrevRecord)
//	{
//		const float flVelLength = m_LagRecord->m_vecVelocity.Length();
//		if (flVelLength > m_LagRecord->m_flMaxSpeed)
//			m_LagRecord->m_vecVelocity *= m_LagRecord->m_flMaxSpeed / flVelLength;
//
//		return m_LagRecord->m_vecVelocity;
//	}
//
//	/* Get animation layers */
//	const AnimationLayer* m_AliveLoop = &m_LagRecord->animlayers[ANIMATION_LAYER_ALIVELOOP];
//	const AnimationLayer* m_PrevAliveLoop = &m_PrevRecord->animlayers[ANIMATION_LAYER_ALIVELOOP];
//	const AnimationLayer* m_Movement = &m_LagRecord->animlayers[ANIMATION_LAYER_MOVEMENT_MOVE];
//	const AnimationLayer* m_PrevMovement = &m_PrevRecord->animlayers[ANIMATION_LAYER_MOVEMENT_MOVE];
//	const AnimationLayer* m_Landing = &m_LagRecord->animlayers[ANIMATION_LAYER_MOVEMENT_LAND_OR_CLIMB];
//	const AnimationLayer* m_PrevLanding = &m_PrevRecord->animlayers[ANIMATION_LAYER_MOVEMENT_LAND_OR_CLIMB];
//
//	/* Recalculate velocity using origin delta */
//	m_LagRecord->m_vecVelocity = (m_LagRecord->m_vecOrigin - m_PrevRecord->m_vecOrigin) * (1.0f / TICKS_TO_TIME(m_LagRecord->m_nSimulationTicks));
//
//	/* Check PlaybackRate */
//	if (m_Movement->m_flPlaybackRate < 0.00001f)
//		m_LagRecord->m_vecVelocity.x = m_LagRecord->m_vecVelocity.y = 0.0f;
//	else
//	{
//		/* Compute velocity using m_flSpeedAsPortionOfRunTopSpeed */
//		float flWeight = m_AliveLoop->m_flWeight;
//		if (flWeight < 1.0f)
//		{
//			/* Check PlaybackRate */
//			if (m_AliveLoop->m_flPlaybackRate == m_PrevAliveLoop->m_flPlaybackRate)
//			{
//				/* Check Sequence */
//				if (m_AliveLoop->m_nSequence == m_PrevAliveLoop->m_nSequence)
//				{
//					/* Very important cycle check */
//					if (m_AliveLoop->m_flCycle > m_PrevAliveLoop->m_flCycle)
//					{
//						/* Check weapon */
//						if (m_AnimationState->pWeapon == pPlayer->GetActiveWeapon())
//						{
//							/* Get m_flSpeedAsPortionOfRunTopSpeed */
//							float m_flSpeedAsPortionOfRunTopSpeed = ((1.0f - flWeight) / 2.8571432f) + 0.55f;
//
//							/* Check m_flSpeedAsPortionOfRunTopSpeed bounds ( from 55% to 90% from the speed ) */
//							if (m_flSpeedAsPortionOfRunTopSpeed > 0.55f && m_flSpeedAsPortionOfRunTopSpeed < 0.9f)
//							{
//								/* Compute velocity */
//								m_LagRecord->m_AnimationVelocity = m_flSpeedAsPortionOfRunTopSpeed * m_LagRecord->m_flMaxSpeed;
//								m_LagRecord->m_nVelocityMode = EFixedVelocity::AliveLoopLayer;
//							}
//							else if (m_flSpeedAsPortionOfRunTopSpeed > 0.9f)
//							{
//								/* Compute velocity */
//								m_LagRecord->m_AnimationVelocity = m_LagRecord->m_vecVelocity.Length2D();
//							}
//						}
//					}
//				}
//			}
//		}
//
//		/* Compute velocity using Movement ( 6 ) weight  */
//		if (m_LagRecord->m_AnimationVelocity <= 0.0f)
//		{
//			/* Check Weight bounds from 10% to 90% from the speed */
//			float flWeight = m_Movement->m_flWeight;
//			if (flWeight > 0.1f && flWeight < 0.9f)
//			{
//				/* Skip on land */
//				if (m_Landing->m_flWeight <= 0.0f)
//				{
//					/* Check Accelerate */
//					if (flWeight > m_PrevMovement->m_flWeight)
//					{
//						/* Skip on direction switch */
//						if (m_LagRecord->animlayers[ANIMATION_LAYER_MOVEMENT_STRAFECHANGE].m_nSequence == m_PrevRecord->animlayers[ANIMATION_LAYER_MOVEMENT_STRAFECHANGE].m_nSequence)
//						{
//							/* Check move sequence */
//							if (m_Movement->m_nSequence == m_PrevMovement->m_nSequence)
//							{
//								/* Check land sequence */
//								if (m_Landing->m_nSequence == m_PrevLanding->m_nSequence)
//								{
//									/* Check stand sequence */
//									if (m_LagRecord->animlayers[ANIMATION_LAYER_ADJUST].m_nSequence == m_PrevRecord->animlayers[ANIMATION_LAYER_ADJUST].m_nSequence)
//									{
//										/* Check Flags */
//										if (m_LagRecord->m_fFlags & FL_ONGROUND)
//										{
//											/* Compute MaxSpeed modifier */
//											float flSpeedModifier = 1.0f;
//											if (m_LagRecord->m_fFlags & FL_DUCKING)
//												flSpeedModifier = 0.34f;
//											else if (m_LagRecord->m_bIsWalking)
//												flSpeedModifier = 0.52f;
//											/* Compute Velocity ( THIS CODE ONLY WORKS IN DUCK AND WALK ) */
//											if (flSpeedModifier < 1.0f)
//											{
//												m_LagRecord->m_AnimationVelocity = (flWeight * (m_LagRecord->m_flMaxSpeed * flSpeedModifier));
//												m_LagRecord->m_nVelocityMode = EFixedVelocity::MovementLayer;
//											}
//										}
//									}
//								}
//							}
//						}
//					}
//				}
//			}
//		}
//	}
//
//	/* Compute velocity from m_Record->m_flAnimationVelocity floating point */
//	if (m_LagRecord->m_AnimationVelocity > 0.0f)
//	{
//		const float flModifier = m_LagRecord->m_AnimationVelocity / m_LagRecord->m_vecVelocity.Length2D();
//		m_LagRecord->m_vecVelocity.x *= flModifier;
//		m_LagRecord->m_vecVelocity.y *= flModifier;
//	}
//
//	/* Prepare data once */
//	const float flVelLength = m_LagRecord->m_vecVelocity.Length();
//
//	/* Clamp velocity if its out bounds */
//	if (flVelLength > m_LagRecord->m_flMaxSpeed)
//		m_LagRecord->m_vecVelocity *= m_LagRecord->m_flMaxSpeed / flVelLength;
//
//	return m_LagRecord->m_vecVelocity;
//}
//
//void CPlayerSimulation::HandleShooting(CBasePlayer* e, LagRecord* record, CCSGOPlayerAnimationState* animstate) {
//
//	//	e->m_angEyeAngles() = record->m_angEyeAngles;
//
//}
//
//void CPlayerSimulation::HandleDormancyLeaving(CBasePlayer* pPlayer, LagRecord* m_Record, CCSGOPlayerAnimationState* m_AnimationState)
//{
//	/* Get animation layers */
//	const AnimationLayer* m_JumpingLayer = &m_Record->animlayers[ANIMATION_LAYER_MOVEMENT_JUMP_OR_FALL];
//	const AnimationLayer* m_LandingLayer = &m_Record->animlayers[ANIMATION_LAYER_MOVEMENT_LAND_OR_CLIMB];
//
//	/* Final m_flLastUpdateTime */
//	float m_flLastUpdateTime = m_Record->m_flSimulationTime - GlobalVars->interval_per_tick;
//
//	/* Fix animation state timing */
//	if (m_Record->m_fFlags & FL_ONGROUND) /* On ground */
//	{
//		/* Use information from landing */
//		int nActivity = pPlayer->SequenceActivity(m_LandingLayer->m_nSequence);
//		if (nActivity == ACT_CSGO_LAND_HEAVY || nActivity == ACT_CSGO_LAND_LIGHT)
//		{
//			/* Compute land duration */
//			float flLandDuration = m_LandingLayer->m_flCycle / m_LandingLayer->m_flPlaybackRate;
//
//			/* Check landing time */
//			float flLandingTime = m_Record->m_flSimulationTime - flLandDuration;
//			if (flLandingTime == m_flLastUpdateTime)
//			{
//				m_AnimationState->bOnGround = true;
//				m_AnimationState->bLanding = true;
//				m_AnimationState->flDuckAdditional = 0.0f;
//			}
//			else if (flLandingTime - GlobalVars->interval_per_tick == m_flLastUpdateTime)
//			{
//				m_AnimationState->bOnGround = false;
//				m_AnimationState->bLanding = false;
//				m_AnimationState->flDuckAdditional = 0.0f;
//			}
//
//			/* Determine duration in air */
//			float flDurationInAir = (m_JumpingLayer->m_flCycle - m_LandingLayer->m_flCycle);
//			if (flDurationInAir < 0.0f)
//				flDurationInAir += 1.0f;
//
//			/* Set time in air */
//			m_AnimationState->flDurationInAir = flDurationInAir / m_JumpingLayer->m_flPlaybackRate;
//
//			/* Check bounds.*/
//			/* There's two conditions to let this data be useful: */
//			/* It's useful if player has landed after the latest client animation update */
//			/* It's useful if player has landed before the previous tick */
//			if (flLandingTime < m_flLastUpdateTime && flLandingTime > m_AnimationState->flLastUpdateTime)
//				m_flLastUpdateTime = flLandingTime;
//		}
//	}
//	else /* In air */
//	{
//		/* Use information from jumping */
//		int nActivity = pPlayer->SequenceActivity(m_JumpingLayer->m_nSequence);
//		if (nActivity == ACT_CSGO_JUMP)
//		{
//			/* Compute duration in air */
//			float flDurationInAir = m_JumpingLayer->m_flCycle / m_JumpingLayer->m_flPlaybackRate;
//
//			/* Check landing time */
//			float flJumpingTime = m_Record->m_flSimulationTime - flDurationInAir;
//			if (flJumpingTime <= m_flLastUpdateTime)
//				m_AnimationState->bOnGround = false;
//			else if (flJumpingTime - GlobalVars->interval_per_tick)
//				m_AnimationState->bOnGround = true;
//
//			/* Check bounds.*/
//			/* There's two conditions to let this data be useful: */
//			/* It's useful if player has jumped after the latest client animation update */
//			/* It's useful if player has jumped before the previous tick */
//			if (flJumpingTime < m_flLastUpdateTime && flJumpingTime > m_AnimationState->flLastUpdateTime)
//				m_flLastUpdateTime = flJumpingTime;
//
//			/* Set time in air */
//			m_AnimationState->flDurationInAir = flDurationInAir - GlobalVars->interval_per_tick;
//
//			/* Disable landing */
//			m_AnimationState->bLanding = false;
//		}
//	}
//
//	/* Set m_flLastUpdateTime */
//	m_AnimationState->flLastUpdateTime = m_flLastUpdateTime;
//}
//
//float CPlayerSimulation::ComputeActivityPlayback(CBasePlayer* pPlayer, LagRecord* m_Record)
//{
//	/* Get animation layers */
//	AnimationLayer* m_JumpingLayer = &m_Record->animlayers[ANIMATION_LAYER_MOVEMENT_JUMP_OR_FALL];
//	AnimationLayer* m_LandingLayer = &m_Record->animlayers[ANIMATION_LAYER_MOVEMENT_LAND_OR_CLIMB];
//
//	/* Determine playback */
//	float flActivityPlayback = 0.0f;
//	switch (m_Record->m_nActivityType)
//	{
//	case EPlayerActivity::Jump:
//	{
//		if (m_JumpingLayer->m_nSequence && m_JumpingLayer)
//			flActivityPlayback = pPlayer->GetAnimstate()->GetLayerSequenceCycleRate(pPlayer, m_JumpingLayer, m_JumpingLayer->m_nSequence);
//	}
//	break;
//
//	case EPlayerActivity::Land:
//	{
//		if (m_LandingLayer->m_nSequence && m_LandingLayer)
//			flActivityPlayback = pPlayer->GetAnimstate()->GetLayerSequenceCycleRate(pPlayer, m_LandingLayer, m_LandingLayer->m_nSequence);
//	}
//	break;
//	}
//
//	return flActivityPlayback;
//}
//
//void CPlayerSimulation::SimulatePlayerInTicks(CBasePlayer* e, LagRecord* record, CCSGOPlayerAnimationState* m_AnimationState, LagRecord* m_PrevRecord) {
//
//	/* Compute activity playback ( jump and land ) */
//	record->m_flActivityPlayback = ComputeActivityPlayback(e, record);
//
//	for (int iSimulationTick = 1; iSimulationTick <= record->m_nSimulationTicks; iSimulationTick++)
//	{
//		//auto simulated_time = m_PrevRecord->simulation_time + TICKS_TO_TIME(i);
//
//		/* Determine simulation time and tick */
//		float flSimulationTime = m_PrevRecord->m_flSimulationTime + TICKS_TO_TIME(iSimulationTick);
//		int iCurrentSimulationTick = TIME_TO_TICKS(flSimulationTime);
//
//		/* Setup game's global data */
//		GlobalVars->curtime = flSimulationTime;
//		GlobalVars->realtime = flSimulationTime;
//		GlobalVars->frametime = GlobalVars->interval_per_tick;
//		GlobalVars->absoluteframetime = GlobalVars->interval_per_tick;
//		GlobalVars->framecount = iCurrentSimulationTick;
//		GlobalVars->tickcount = iCurrentSimulationTick;
//		GlobalVars->interpolation_amount = 0.0f;
//
//		/* Set player data */
//		e->m_flDuckAmount() = interpolate(m_PrevRecord->m_flDuckAmout, record->m_flDuckAmout, iSimulationTick, record->m_nSimulationTicks);
//		e->m_angEyeAngles() = m_PrevRecord->m_angEyeAngles;
//
//		/* Simulate origin */
//		e->m_vecOrigin() = interpolate(m_PrevRecord->m_vecOrigin, record->m_vecOrigin, iSimulationTick, record->m_nSimulationTicks);
//		e->SetAbsOrigin(e->m_vecOrigin());
//
//		/* Activity simulation */
//		if (flSimulationTime < record->m_flSimulationTime)
//		{
//
//			if (record->m_nActivityType != EPlayerActivity::NoActivity)
//			{
//				if (iCurrentSimulationTick == record->m_nActivityTick)
//				{
//					/* Compute current layer */
//					int nLayer = ANIMATION_LAYER_MOVEMENT_JUMP_OR_FALL;
//					if (record->m_nActivityType == EPlayerActivity::Land)
//						nLayer = ANIMATION_LAYER_MOVEMENT_LAND_OR_CLIMB;
//
//					/* C_CSGOPlayerAnimationState::SetLayerSequence */
//					e->GetAnimlayers()[nLayer].m_flCycle = 0.0f;
//					e->GetAnimlayers()[nLayer].m_flWeight = 0.0f;
//					e->GetAnimlayers()[nLayer].m_flPlaybackRate = record->m_flActivityPlayback;
//
//					/* Force player's ground state */
//					if (record->m_nActivityType == EPlayerActivity::Jump)
//						e->m_fFlags() &= ~FL_ONGROUND;
//					else if (record->m_nActivityType == EPlayerActivity::Land)
//						e->m_fFlags() |= FL_ONGROUND;
//				}
//				else if (iCurrentSimulationTick < record->m_nActivityTick)
//				{
//					/* Force player's ground state */
//					if (record->m_nActivityType == EPlayerActivity::Jump)
//						e->m_fFlags() |= FL_ONGROUND;
//					else if (record->m_nActivityType == EPlayerActivity::Land)
//						e->m_fFlags() &= ~FL_ONGROUND;
//				}
//			}
//		}
//		else /* Set the latest networked data for the latest simulation tick */
//		{
//			e->m_fFlags() = record->m_fFlags;
//			e->m_flDuckAmount() = record->m_flDuckAmout;
//			e->m_angEyeAngles() = record->m_angEyeAngles;
//		}
//
//		/* Set velocity */
//		Vector& vecVelocity = e->m_vecVelocity();
//		vecVelocity.x = interpolate(m_PrevRecord->m_vecVelocity.x, record->m_vecVelocity.x, iSimulationTick, record->m_nSimulationTicks);
//		vecVelocity.y = interpolate(m_PrevRecord->m_vecVelocity.y, record->m_vecVelocity.y, iSimulationTick, record->m_nSimulationTicks);
//		e->m_vecAbsVelocity() = vecVelocity;
//	}
//	e->InvalidatePhysicsRecursive(VELOCITY_CHANGED);
//}
//
//CPlayerSimulation* PlayerSimulation = new CPlayerSimulation;