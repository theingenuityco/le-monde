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
  pikisTexture = textureManager.getTexture(Spawner::TEXTURE_KEY);

  // Calculate layout first to determine window size
  const float buttonPadding = 4.0f; // Inner padding for buttons
  const float buttonSize = 48.0f;   // Total button size (including padding)
  const float imageSize =
      buttonSize - buttonPadding * 2; // Image content size for ImageButton
  const float slotSpacing = 8.0f;     // Spacing between slots
  const int numSlots = numInventorySlots;
  const float totalWidth = numSlots * buttonSize + (numSlots - 1) * slotSpacing;
  const float windowPadding = 8.0f; // Padding around the slots
  const float windowWidth = totalWidth + windowPadding * 2;
  const float windowHeight =
      buttonSize + windowPadding * 2; // Tight fit around slots

  // Set position to center horizontally at bottom of screen
  ImGui::SetNextWindowPos(
      ImVec2((ImGui::GetIO().DisplaySize.x - windowWidth) / 2.0f,
             ImGui::GetIO().DisplaySize.y - windowHeight - 10.0f),
      ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(windowWidth, windowHeight), ImGuiCond_Always);

  // Begin the toolbar window with strict size control
  ImGuiWindowFlags window_flags =
      ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
      ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
      ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollWithMouse |
      ImGuiWindowFlags_AlwaysAutoResize;

  // Store original styles to restore later
  ImVec2 originalFramePadding = ImGui::GetStyle().FramePadding;
  float originalWindowBgAlpha = ImGui::GetStyle().Colors[ImGuiCol_WindowBg].w;
  ImVec4 originalButtonColor = ImGui::GetStyle().Colors[ImGuiCol_Button];
  ImVec4 originalButtonHoveredColor =
      ImGui::GetStyle().Colors[ImGuiCol_ButtonHovered];
  ImVec4 originalButtonActiveColor =
      ImGui::GetStyle().Colors[ImGuiCol_ButtonActive];

  // Make window background transparent
  ImGui::GetStyle().Colors[ImGuiCol_WindowBg].w = 0.0f;

  // Set dark button colors
  ImGui::GetStyle().Colors[ImGuiCol_Button] =
      ImVec4(0.4f, 0.4f, 0.4f, 0.3f); // Lighter gray, more transparent
  ImGui::GetStyle().Colors[ImGuiCol_ButtonHovered] =
      ImVec4(0.5f, 0.5f, 0.5f, 0.5f); // Even lighter on hover
  ImGui::GetStyle().Colors[ImGuiCol_ButtonActive] =
      ImVec4(0.6f, 0.6f, 0.6f, 0.7f); // Lightest when pressed

  ImGui::Begin("Toolbar", nullptr, window_flags);

  const float startX = windowPadding; // Start at the window padding

  // Set inner padding for all buttons
  ImGui::GetStyle().FramePadding = ImVec2(buttonPadding, buttonPadding);

  // Draw inventory slots
  for (int i = 0; i < numInventorySlots; i++) {
    ImGui::SetCursorPos(
        ImVec2(startX + i * (buttonSize + slotSpacing), windowPadding));

    if (i == 0) {
      // Draw Pikis button with ImageButton (using imageSize for content)
      if (pikisTexture.id != 0) {
        if (ImGui::ImageButton("##pikis",
                               (ImTextureID)(uintptr_t)pikisTexture.id,
                               ImVec2(imageSize, imageSize), ImVec2(0, 0),
                               ImVec2(1, 1), ImVec4(0, 0, 0, 0))) {
          pikisButtonPressed = !pikisButtonPressed;
        }
      } else {
        // Fallback to regular button if texture not loaded
        if (ImGui::Button("P", ImVec2(buttonSize, buttonSize))) {
          pikisButtonPressed = !pikisButtonPressed;
        }
      }
    } else {
      // Draw numbered slots as regular buttons (using buttonSize for total
      // size)
      char slotText[3];
      snprintf(slotText, sizeof(slotText), "%d", (i + 1) % 10);

      if (ImGui::Button(slotText, ImVec2(buttonSize, buttonSize))) {
        // Handle slot selection
      }
    }
  }

  // Restore original styles
  ImGui::GetStyle().FramePadding = originalFramePadding;
  ImGui::GetStyle().Colors[ImGuiCol_WindowBg].w = originalWindowBgAlpha;
  ImGui::GetStyle().Colors[ImGuiCol_Button] = originalButtonColor;
  ImGui::GetStyle().Colors[ImGuiCol_ButtonHovered] = originalButtonHoveredColor;
  ImGui::GetStyle().Colors[ImGuiCol_ButtonActive] = originalButtonActiveColor;

  ImGui::End();
}
