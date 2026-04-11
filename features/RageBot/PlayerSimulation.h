#pragma once
#include <array>

#include "../../SDK/Globals.h"
#include "../../SDK/Interfaces.h"

struct LagRecord;

class CPlayerSimulation {
private:
	template < class T >
	T interpolate(const T& current, const T& target, const int progress, const int maximum)
	{
		return current + (((target - current) / maximum) * progress);
	}

public:
	void SimulatePlayerActivity(CBasePlayer* pPlayer, LagRecord* m_LagRecord, LagRecord* m_PrevRecord);
	Vector DeterminePlayerVelocity(CBasePlayer* pPlayer, LagRecord* m_LagRecord, LagRecord* m_PrevRecord, CCSGOPlayerAnimationState* m_AnimationState);
	void HandleShooting(CBasePlayer* e, LagRecord* record, CCSGOPlayerAnimationState* animstate);
	void HandleDormancyLeaving(CBasePlayer* pPlayer, LagRecord* m_Record, CCSGOPlayerAnimationState* m_AnimationState);
	float ComputeActivityPlayback(CBasePlayer* pPlayer, LagRecord* m_Record);
	void SimulatePlayerInTicks(CBasePlayer* e, LagRecord* record, CCSGOPlayerAnimationState* m_AnimationState, LagRecord* m_PrevRecord);
};

extern CPlayerSimulation* PlayerSimulation;
