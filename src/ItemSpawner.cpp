#include "ItemSpawner.h"

#include <Logging.h>
#include <IconsMaterialDesign.h>
#include <Globals.h>

#include <Glacier/ZGameLoopManager.h>
#include <Glacier/ZScene.h>

void ItemSpawner::OnEngineInitialized() {
    Logger::Info("ItemSpawner has been initialized!");

    // Register a function to be called on every game frame while the game is in play mode.
    const ZMemberDelegate<ItemSpawner, void(const SGameUpdateEvent&)> s_Delegate(this, &ItemSpawner::OnFrameUpdate);
    Globals::GameLoopManager->RegisterFrameUpdate(s_Delegate, 1, EUpdateMode::eUpdatePlayMode);

    // Install a hook to print the name of the scene every time the game loads a new one.
    Hooks::ZEntitySceneContext_LoadScene->AddDetour(this, &ItemSpawner::OnLoadScene);
}

ItemSpawner::~ItemSpawner() {
    // Unregister our frame update function when the mod unloads.
    const ZMemberDelegate<ItemSpawner, void(const SGameUpdateEvent&)> s_Delegate(this, &ItemSpawner::OnFrameUpdate);
    Globals::GameLoopManager->UnregisterFrameUpdate(s_Delegate, 1, EUpdateMode::eUpdatePlayMode);
}

void ItemSpawner::OnDrawMenu() {
    // Toggle our message when the user presses our button.
    if (ImGui::Button(ICON_MD_LOCAL_FIRE_DEPARTMENT " ItemSpawner")) {
        m_ShowMessage = !m_ShowMessage;
    }
}

void ItemSpawner::OnDrawUI(bool p_HasFocus) {
    if (m_ShowMessage) {
        // Show a window for our mod.
        if (ImGui::Begin("ItemSpawner", &m_ShowMessage)) {
            // Only show these when the window is expanded.
            ImGui::Text("Hello from ItemSpawner!");
        }
        ImGui::End();
    }
}

void ItemSpawner::OnFrameUpdate(const SGameUpdateEvent &p_UpdateEvent) {
    // This function is called every frame while the game is in play mode.
}

DEFINE_PLUGIN_DETOUR(ItemSpawner, void, OnLoadScene, ZEntitySceneContext* th, ZSceneData& p_SceneData) {
    Logger::Debug("Loading scene: {}", p_SceneData.m_sceneName);
    return HookResult<void>(HookAction::Continue());
}

DECLARE_ZHM_PLUGIN(ItemSpawner);
