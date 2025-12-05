#include "ItemSpawner.h"

#include <Logging.h>
#include <IconsMaterialDesign.h>
#include <Globals.h>

#include <Glacier/ZGameLoopManager.h>
#include <Glacier/ZItem.h>
#include <Glacier/ZScene.h>
#include <Glacier/THashMap.h>
#include <Glacier/ZInventory.h>
#include <Glacier/ZModule.h>
#include <Glacier/ZContentKitManager.h>

#include <Glacier/ZGameStats.h>
#include <Glacier/SExternalReferences.h>

#include <Hooks.h>




ItemSpawner::ItemSpawner(): m_ShowMessage(false), m_PendingSpawn(false),
      m_ItemRepoId(ZString("AF8A7B6C-692C-4A76-B9BC-2B91CE32BCBC")) {}


void ItemSpawner::SpawnItemInInventory() {
    auto s_LocalHitman = SDK()->GetLocalPlayer();
    if (!s_LocalHitman) {
        Logger::Error("ItemSpawner: No local hitman, cannot spawn inventory item.");
        return;
    }

    const auto* s_Controllers =
        &s_LocalHitman.m_pInterfaceRef->m_pCharacter.m_pInterfaceRef
            ->m_rSubcontrollerContainer.m_pInterfaceRef->m_aReferencedControllers;

    auto* s_Inventory =
        static_cast<ZCharacterSubcontrollerInventory*>((*s_Controllers)[6].m_pInterfaceRef);

    if (!s_Inventory) {
        Logger::Error("ItemSpawner: Failed to get inventory subcontroller.");
        return;
    }

    Logger::Info("ItemSpawner: Spawning repository item into inventory: {}", m_ItemRepoId.ToString());

    TArray<ZRepositoryID> s_ModifierIds;

    Functions::ZCharacterSubcontrollerInventory_CreateItem->Call(
        s_Inventory,
        m_ItemRepoId,
        ZString(""),   // no online instance id
        s_ModifierIds,
        ZCharacterSubcontrollerInventory::ECreateItemType::ECIT_CarriedItem
    );
}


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
        if (ImGui::Begin("ItemSpawner", &m_ShowMessage)) {
            ImGui::Text("Spawn a test item into the player inventory.");

            if (ImGui::Button("Spawn Item In Inventory")) {
                m_PendingSpawn = true;
            }
        }
        ImGui::End();
    }
}

void ItemSpawner::OnFrameUpdate(const SGameUpdateEvent &p_UpdateEvent) {
    // This function is called every frame while the game is in play mode.
    if (!m_PendingSpawn) {
        return;
    }

    m_PendingSpawn = false;
    SpawnItemInInventory();
}

DEFINE_PLUGIN_DETOUR(ItemSpawner, void, OnLoadScene, ZEntitySceneContext* th, SSceneInitParameters& p_parameters) {
    (void)th;  // silence unused warning if you don't use it
    Logger::Info("Loading scene: {}", p_parameters.m_SceneResource);
    return HookResult<void>(HookAction::Continue());
}


DECLARE_ZHM_PLUGIN(ItemSpawner);
