#pragma once

#include <Glacier/ZScene.h>          // <- defines SSceneInitParameters
#include <IPluginInterface.h>
#include <Glacier/SGameUpdateEvent.h>
#include <Glacier/ZResourceID.h>   // ZRepositoryID
#include <Glacier/ZInventory.h>    // ZCharacterSubcontrollerInventory
// no need for ZResource / repo vectors / categories for this simple mod

// Forward declarations needed for the scene detour macro
class ZEntitySceneContext;
struct ZSceneData;

class ItemSpawner : public IPluginInterface {
public:
    ItemSpawner();
    ~ItemSpawner() override;

    void OnEngineInitialized() override;
    void OnDrawMenu() override;
    void OnDrawUI(bool p_HasFocus) override;

private:
    void OnFrameUpdate(const SGameUpdateEvent& p_UpdateEvent);
    void SpawnItemInInventory();

    // Hook for scene loading (used in the .cpp with DEFINE_PLUGIN_DETOUR)
    DECLARE_PLUGIN_DETOUR(ItemSpawner, void, OnLoadScene, ZEntitySceneContext*, SSceneInitParameters&);


private:
    bool m_ShowMessage = false;
    bool m_PendingSpawn = false;

    // Repository ID of the item to spawn (initialized in the .cpp constructor)
    ZRepositoryID m_ItemRepoId;
};

// Register the plugin type with the framework
DEFINE_ZHM_PLUGIN(ItemSpawner)
