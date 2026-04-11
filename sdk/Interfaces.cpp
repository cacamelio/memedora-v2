#include "Interfaces.h"

#include "../Utils/Utils.h"
#include "Globals.h"

#include "../securitysolutions/xor.hpp"

IClientEntityList* EntityList;
IVEngineClient* EngineClient;
CGameUI* GameUi;
IBaseClientDLL* Client;
IClientMode* ClientMode;
IDirect3DDevice9* DirectXDevice;
ICvar* CVar;
IPrediction* Prediction;
CGlobalVarsBase* GlobalVars;
CClientState* ClientState;
ISurface* Surface;
IInputSystem* InputSystem;
IPanel* VPanel;
CCSPlayerResource* PlayerResource;
IWeaponSystem* WeaponSystem;
ILocalize* Localize;
CGlowObjectManager* GlowObjectManager;
IMaterialSystem* MaterialSystem;
IVModelInfoClient* ModelInfoClient;
IVModelRender* ModelRender;
IStudioRender* StudioRender;
IVRenderView* RenderView;
CInput* Input;
IEngineTrace* EngineTrace;
IGameMovement* GameMovement;
IMoveHelper* MoveHelper;
IPhysicsSurfaceProps* PhysicSurfaceProps;
IGameEventManager2* GameEventManager;
IViewRenderBeams* ViewRenderBeams;
IVDebugOverlay* DebugOverlay;
IMDLCache* MDLCache;
IKeyValuesSystem* KeyValuesSystem;
IEngineSound* EngineSound;
IEffects* Effects;
INetworkStringTableContainer* NetworkStringTableContainer;
ISteamHTTP* SteamHTTP;
CStaticPropMgr* StaticPropMgr;
CHud* CSGOHud;

void Interfaces::Initialize() {
	EntityList = (IClientEntityList*)Utils::CreateInterface(xo("client.dll"), xo("VClientEntityList003"));
	EngineClient = (IVEngineClient*)Utils::CreateInterface(xo("engine.dll"), xo("VEngineClient014"));
	Client = (IBaseClientDLL*)Utils::CreateInterface(xo("client.dll"), xo("VClient018"));
	CVar = (ICvar*)Utils::CreateInterface(xo("vstdlib.dll"), xo("VEngineCvar007"));
	Prediction = (IPrediction*)Utils::CreateInterface(xo("client.dll"), xo("VClientPrediction001"));
	Surface = (ISurface*)Utils::CreateInterface(xo("vguimatsurface.dll"), xo("VGUI_Surface031"));
	InputSystem = (IInputSystem*)Utils::CreateInterface(xo("inputsystem.dll"), xo("InputSystemVersion001"));
	VPanel = (IPanel*)Utils::CreateInterface(xo("vgui2.dll"), xo("VGUI_Panel009"));
	Localize = (ILocalize*)Utils::CreateInterface(xo("localize.dll"), xo("Localize_001"));
	MaterialSystem = (IMaterialSystem*)Utils::CreateInterface(xo("materialsystem.dll"), xo("VMaterialSystem080"));
	ModelRender = (IVModelRender*)Utils::CreateInterface(xo("engine.dll"), xo("VEngineModel016"));
	GameUi = (CGameUI*)Utils::CreateInterface("client.dll", "GameUI011");
	StudioRender = (IStudioRender*)Utils::CreateInterface(xo("studiorender.dll"), xo("VStudioRender026"));
	ModelInfoClient = (IVModelInfoClient*)Utils::CreateInterface(xo("engine.dll"), xo("VModelInfoClient004"));
	RenderView = (IVRenderView*)Utils::CreateInterface(xo("engine.dll"), xo("VEngineRenderView014"));
	EngineTrace = (IEngineTrace*)Utils::CreateInterface(xo("engine.dll"), xo("EngineTraceClient004"));
	GameMovement = (IGameMovement*)Utils::CreateInterface(xo("client.dll"), xo("GameMovement001"));
	GameEventManager = (IGameEventManager2*)Utils::CreateInterface(xo("engine.dll"), xo("GAMEEVENTSMANAGER002"));
	PhysicSurfaceProps = (IPhysicsSurfaceProps*)(Utils::CreateInterface(xo("vphysics.dll"), xo("VPhysicsSurfaceProps001")));
	DebugOverlay = (IVDebugOverlay*)Utils::CreateInterface(xo("engine.dll"), xo("VDebugOverlay004"));
	MDLCache = (IMDLCache*)Utils::CreateInterface(xo("datacache.dll"), xo("MDLCache004"));
	EngineSound = (IEngineSound*)Utils::CreateInterface(xo("engine.dll"), xo("IEngineSoundClient003"));
	Effects = (IEffects*)Utils::CreateInterface(xo("client.dll"), xo("IEffects001"));
	NetworkStringTableContainer = (INetworkStringTableContainer*)Utils::CreateInterface(xo("engine.dll"), xo("VEngineClientStringTable001"));
	StaticPropMgr = (CStaticPropMgr*)Utils::CreateInterface(xo("engine.dll"), xo("StaticPropMgrClient005"));
	GlobalVars = **(CGlobalVarsBase***)(Utils::PatternScan(xo("client.dll"), xo("A1 ? ? ? ? 5E 8B 40 10"), 0x1));
	DirectXDevice = **(IDirect3DDevice9***)(Utils::PatternScan(xo("shaderapidx9.dll"), xo("A1 ? ? ? ? 50 8B 08 FF 51 0C"), 0x1));
	PlayerResource = **(CCSPlayerResource***)(Utils::PatternScan(xo("client.dll"), xo("8B 3D ? ? ? ? 85 FF 0F 84 ? ? ? ? 81 C7"), 0x2));
	WeaponSystem = *(IWeaponSystem**)(Utils::PatternScan(xo("client.dll"), xo("8B 35 ? ? ? ? FF 10 0F B7 C0"), 0x2));
	GlowObjectManager = *(CGlowObjectManager**)(Utils::PatternScan(xo("client.dll"), xo("0F 11 05 ? ? ? ? 83 C8 01"), 0x3));
	ViewRenderBeams = *(IViewRenderBeams**)(Utils::PatternScan(xo("client.dll"), xo("B9 ? ? ? ? 50 A1 ? ? ? ? FF 50 14"), 0x1));
	SteamHTTP = (ISteamHTTP*)(reinterpret_cast<uint32_t**>(reinterpret_cast<char**>(reinterpret_cast<char*>(Utils::PatternScan(xo("client.dll"), xo("B9 ? ? ? ? E8 ? ? ? ? 83 3D ? ? ? ? ? 0F 84"))) + 1)[0] + 48)[0]);
	CSGOHud = CHud::Get();

	KeyValuesSystem = reinterpret_cast<KeyValuesSystemFn>(Utils::GetExportAddress(Utils::GetModuleBaseHandle(xo("vstdlib.dll")), xo("KeyValuesSystem")))();

	ClientMode = **(IClientMode***)((*(uintptr_t**)Client)[10] + 0x5);
	ClientState = **(CClientState***)((*(uintptr_t**)EngineClient)[12] + 0x10);
	Input = *(CInput**)((*(uintptr_t**)Client)[16] + 1);

	cvars.r_aspectratio = CVar->FindVar(xo("r_aspectratio"));
	cvars.mat_postprocessing_enable = CVar->FindVar(xo("mat_postprocess_enable"));
	cvars.r_DrawSpecificStaticProp = CVar->FindVar(xo("r_DrawSpecificStaticProp"));
	cvars.fog_override = CVar->FindVar(xo("fog_override"));
	cvars.fog_color = CVar->FindVar(xo("fog_color"));
	cvars.post_processing = CVar->FindVar(xo("fog_color"));
	cvars.fog_start = CVar->FindVar(xo("fog_start"));
	cvars.fog_end = CVar->FindVar(xo("fog_end"));
	cvars.fog_maxdensity = CVar->FindVar(xo("fog_maxdensity"));
	cvars.sv_cheats = CVar->FindVar(xo("sv_cheats"));
	cvars.molotov_throw_detonate_time = CVar->FindVar(xo("molotov_throw_detonate_time"));
	cvars.sv_gravity = CVar->FindVar(xo("sv_gravity"));
	cvars.weapon_recoil_scale = CVar->FindVar(xo("weapon_recoil_scale"));
	cvars.sv_jump_impulse = CVar->FindVar(xo("sv_jump_impulse"));
	cvars.sv_maxunlag = CVar->FindVar(xo("sv_maxunlag"));
	cvars.cl_csm_shadows = CVar->FindVar("cl_csm_shadows");
	cvars.cl_foot_contact_shadows = CVar->FindVar(xo("cl_foot_contact_shadows"));
	cvars.cl_lagcompensation = CVar->FindVar(xo("cl_lagcompensation"));
	cvars.cl_interp_ratio = CVar->FindVar(xo("cl_interp_ratio"));
	cvars.cl_interp = CVar->FindVar(xo("cl_interp"));
	cvars.weapon_debug_spread_show = CVar->FindVar(xo("weapon_debug_spread_show"));
	cvars.r_drawsprites = CVar->FindVar(xo("r_drawsprites"));
	cvars.zoom_sensitivity_ratio_mouse = CVar->FindVar(xo("zoom_sensitivity_ratio_mouse"));
	cvars.mp_damage_headshot_only = CVar->FindVar(xo("mp_damage_headshot_only"));
	cvars.mp_friendlyfire = CVar->FindVar(xo("mp_friendlyfire"));
	cvars.net_earliertempents = CVar->FindVar(xo("net_earliertempents"));
	cvars.cl_threaded_bone_setup = CVar->FindVar(xo("cl_threaded_bone_setup"));
	cvars.dsp_slow_cpu = CVar->FindVar(xo("dsp_slow_cpu"));
	cvars.r_eyegloss = CVar->FindVar(xo("r_eyegloss"));
	cvars.r_eyemove = CVar->FindVar(xo("r_eyemove"));
	cvars.cl_pred_doresetlatch = CVar->FindVar(xo("cl_pred_doresetlatch"));
	cvars.sv_clockcorrection_msecs = CVar->FindVar(xo("sv_clockcorrection_msecs"));
	cvars.sv_maxusrcmdprocessticks = CVar->FindVar(xo("sv_maxusrcmdprocessticks"));
	cvars.sv_infinite_ammo = CVar->FindVar(xo("sv_infinite_ammo"));
	cvars.sensitivity = CVar->FindVar(xo("sensitivity"));
	cvars.default_fov = CVar->FindVar(xo("default_fov"));
	cvars.ff_damage_reduction_grenade = CVar->FindVar(xo("ff_damage_reduction_grenade"));
}