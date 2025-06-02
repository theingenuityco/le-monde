#include "toolbar.hpp"
#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

Toolbar::Toolbar() : Entity(EntityType::EntityGui) {
  // Initialize texture as null
  pikisTexture = {0};
}

Toolbar::~Toolbar() {
  if (pikisTexture.id != 0) {
    UnloadTexture(pikisTexture);
  }
}

void Toolbar::ready() {
  // Load Pikis texture
  Image pikisImage = GenImageColor(40, 40, WHITE);
  // Draw a simple Pikis face on the image
  ImageDrawCircle(&pikisImage, 20, 15, 5, BLACK); // Left eye
  ImageDrawCircle(&pikisImage, 30, 15, 5, BLACK); // Right eye
  ImageDrawCircle(&pikisImage, 25, 25, 8, BLACK); // Mouth
  pikisTexture = LoadTextureFromImage(pikisImage);
  UnloadImage(pikisImage);
}

void Toolbar::update() {}

void Toolbar::draw() {
  if (pikisTexture.id != 0) {
    DrawTexture(pikisTexture, 20, 20, WHITE);
  }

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
      // Draw Pikis texture centered in the slot
      if (pikisTexture.id != 0) {
        float texX = slotRect.x + (slotRect.width - pikisTexture.width) / 2;
        float texY = slotRect.y + (slotRect.height - pikisTexture.height) / 2;
        DrawTexture(pikisTexture, texX, texY, WHITE);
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
