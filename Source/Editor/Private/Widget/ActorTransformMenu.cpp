/**
 * @file
 * @brief 선택한 액터의 변환을 편집하는 메뉴를 구성합니다.
 * @ingroup Editor
 */

#include "Widget/ActorTransformMenu.h"
#include "Editor/FEditorContext.h"

#include <imgui.h>

namespace Editor::ActorTransformMenu {

    void Draw(Editor::FEditorContext& Context) {
        if (ImGui::BeginMenu("Transform", !Context.GetSelectedActors().empty())) {
            if (ImGui::MenuItem("Lock Item Movement", nullptr, Context.HasSelectedTransformLockedActors(), Context.CanEditWorld() && !Context.IsSceneEditActive())) {
                Context.ToggleSelectedActorsTransformLock();
            }

            ImGui::EndMenu();
        }
    }

}
