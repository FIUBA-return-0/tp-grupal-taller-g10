#ifndef ITEM_BUNDLE_VIEW_H
#define ITEM_BUNDLE_VIEW_H

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "../../render/sprite_maps/item_map.h"
#include "../../resources/audio/sound_manager.h"
#include "../../state/models/bundle_item_model.h"
#include "../../state/models/items_bundle_model.h"
#include "../components/label.h"

#include "bundle_view.h"

class ItemBundleView: public BundleView {
private:
    TextureManager& texture_manager;
    TextManager& text_manager;
    SoundManager& sound_manager;
    ItemMap& item_map;
    std::function<void(BundleType)> on_donate;

    void updateFromModel(const ItemsBundleModel& model);

    std::unique_ptr<Panel> create_list_item(const BundleItemModel& item);

public:
    ItemBundleView(TextureManager& texture_manager, TextManager& text_manager,
                   SoundManager& sound_manager, ItemMap& item_map, const ItemsBundleModel& model,
                   std::function<void(BundleType)> on_donate, std::function<void()> on_close);
};

#endif
