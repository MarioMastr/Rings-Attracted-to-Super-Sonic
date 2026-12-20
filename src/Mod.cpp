#include "Game.hpp"
#include "All.hpp"

#if RETRO_USE_MOD_LOADER
DLLExport bool32 LinkModLogic(EngineInfo *info, const char *id);

#define ADD_PUBLIC_FUNC(func) Mod::PublicFunctions::Add(#func, &func)
#define REGISTER_STATE_HOOK(state, priority) Mod::RegisterStateHook<&state##_Hook>(state, priority)
#endif

using namespace GameLogic;

void LinkGameLogic(EngineInfo *info [[maybe_unused]])
{
    globals = Mod::GetGlobals<GlobalVariables>();

    Ring::State_Attracted = Mod::PublicFunctions::Get(nullptr, "Ring_State_Attracted");
    Ring::Draw_Normal = Mod::PublicFunctions::Get(nullptr, "Ring_Draw_Normal");
    REGISTER_STATE_HOOK(Ring::State_Attracted, true);
#if RETRO_MOD_LOADER_VER == 2
    Ring::Collect = Mod::PublicFunctions::Get(nullptr, "Ring_Collect");
    Ring::State_Normal = Mod::PublicFunctions::Get(nullptr, "Ring_State_Normal");
    Ring::State_Lost = Mod::PublicFunctions::Get(nullptr, "Ring_State_Lost");
    REGISTER_STATE_HOOK(Ring::State_Normal, true);
    REGISTER_STATE_HOOK(Ring::State_Lost, true);
#elif RETRO_MOD_LOADER_VER == 3
    REGISTER_FUNC_HOOK(Ring::Collect_Hook);
#endif
}

#if RETRO_USE_MOD_LOADER
void InitModAPI(void);

bool32 LinkModLogic(EngineInfo *info, const char *id)
{
	Mod::modID = id;

#if RETRO_REV02
    LinkGameLogicDLL(info);
#else
    LinkGameLogicDLL(*info);
#endif

    return true;
}
#endif
