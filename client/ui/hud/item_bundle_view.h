#ifndef ITEM_BUNDLE_VIEW_H
#define ITEM_BUNDLE_VIEW_H

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "../../audio/sound_manager.h"
#include "../../core/models/bundle_item_model.h"
#include "../../core/models/items_bundle_model.h"
#include "../components/label.h"

#include "bundle_view.h"

class ItemBundleView: public BundleView {
private:
    std::function<void()> on_donate;

public:
    ItemBundleView(TextureManager& texture_manager, TextManager& text_manager,
                   SoundManager& sound_manager, const ItemsBundleModel& model,
                   std::function<void()> on_donate, std::function<void()> on_close);
};

#endif
