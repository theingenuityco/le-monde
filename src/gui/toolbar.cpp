#include "toolbar.hpp"
#include "entities/spawner.hpp"
#include "imgui.h"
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
  pikisTexture = textureManager.getTexture(TextureKey::Spawner);

  // Set initial position and size for the toolbar
  ImGui::SetNextWindowPos(ImVec2(0, ImGui::GetIO().DisplaySize.y - 60),
                          ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x, 60),
                           ImGuiCond_FirstUseEver);

  // Begin the toolbar window with no title bar and no resize
  ImGuiWindowFlags window_flags =
      ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
      ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
      ImGuiWindowFlags_NoCollapse;

  ImGui::Begin("Toolbar", nullptr, window_flags);

  // Calculate layout
  const float slotSize = 40.0f;
  const float padding = 8.0f;
  const float contentScale = 0.8f;
  const int numSlots = numInventorySlots;
  const float totalWidth = numSlots * slotSize + (numSlots - 1) * padding;
  const float startX = (ImGui::GetWindowWidth() - totalWidth) / 2.0f;

  // Draw inventory slots
  for (int i = 0; i < numInventorySlots; i++) {
    ImGui::SetCursorPos(ImVec2(startX + i * (slotSize + padding), 10));

    if (i == 0) {
      // Draw Pikis button with texture
      if (ImGui::Button("##pikis", ImVec2(slotSize, slotSize))) {
        pikisButtonPressed = !pikisButtonPressed;
      }

      // Draw Pikis texture if available
      if (pikisTexture.id != 0) {
        ImGui::SetCursorPos(ImVec2(startX + i * (slotSize + padding), 10));
        float scale = fminf(slotSize * contentScale / pikisTexture.width,
                            slotSize * contentScale / pikisTexture.height);
        float scaledWidth = pikisTexture.width * scale;
        float scaledHeight = pikisTexture.height * scale;

        ImGui::Image((ImTextureID)(uintptr_t)pikisTexture.id,
                     ImVec2(scaledWidth, scaledHeight));
      }
    } else {
      // Draw numbered slots
      char slotText[3];
      snprintf(slotText, sizeof(slotText), "%d", i);

      if (ImGui::Button(slotText, ImVec2(slotSize, slotSize))) {
        // Handle slot selection
      }
    }
  }

  ImGui::End();
}
