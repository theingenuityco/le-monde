#include "toolbar.hpp"
#include "entities/spawner.hpp"
#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "texture_manager.hpp"

Toolbar::Toolbar() : Entity(EntityType::EntityGui) {
  // Initialize texture as null
  pikisTexture = {0};
}

Toolbar::~Toolbar() {
  // No need to unload texture as it's managed by TextureManager
}

void Toolbar::ready() {}

void Toolbar::update() {}

void Toolbar::draw() {

  auto &textureManager = TextureManager::getInstance();
  pikisTexture = textureManager.getTexture(TextureKey::Piki);
  printf("pikisTexture.id: %d\n", pikisTexture.id);
  const float slotSize = 40.0f;
  const float padding = 5.0f;
  const int numSlots = numInventorySlots;
  const float totalWidth = numSlots * slotSize + (numSlots - 1) * padding;
  const float screenWidth = (float)GetScreenWidth();
  const float screenHeight = (float)GetScreenHeight();
  const float startX = (screenWidth - totalWidth) / 2.0f;
  const float marginBottom = 20.0f;
  const float startY = screenHeight - slotSize - marginBottom;

  // Draw background panel
  Rectangle panelRect = {startX - padding, startY - padding,
                         totalWidth + padding * 2, slotSize + padding * 2};
  GuiGroupBox(panelRect, "Inventory");

  for (int i = 0; i < numInventorySlots; i++) {
    Rectangle slotRect = {startX + i * (slotSize + padding), startY, slotSize,
                          slotSize};

    if (i == 0) {
      // Draw button border and handle interaction
      if (GuiButton(slotRect, "")) {
        pikisButtonPressed = !pikisButtonPressed;
      }
      // Draw Pikis texture centered and scaled in the slot
      if (pikisTexture.id != 0) {
        // Calculate scale to fit within slot while maintaining aspect ratio
        float scale = fminf(slotSize / pikisTexture.width,
                            slotSize / pikisTexture.height);
        float scaledWidth = pikisTexture.width * scale;
        float scaledHeight = pikisTexture.height * scale;

        // Center the scaled texture in the slot
        float texX = slotRect.x + (slotRect.width - scaledWidth) / 2;
        float texY = slotRect.y + (slotRect.height - scaledHeight) / 2;

        // Draw the scaled texture
        DrawTexturePro(
            pikisTexture,
            {0, 0, (float)pikisTexture.width, (float)pikisTexture.height},
            {texX, texY, scaledWidth, scaledHeight}, {0, 0}, 0, WHITE);
      }
    } else {
      // Numbered slots
      char slotText[3];
      snprintf(slotText, sizeof(slotText), "%d", i);
      if (GuiButton(slotRect, slotText)) {
        // Handle slot selection
      }
    }
  }
}
