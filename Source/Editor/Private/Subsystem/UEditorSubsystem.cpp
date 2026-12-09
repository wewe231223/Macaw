/**
 * @file
 * @brief 에디터 수명을 따르는 서브시스템의 공통 동작을 제공합니다.
 * @ingroup Editor
 */

#include "Editor/Subsystem/UEditorSubsystem.h"
#include "Editor/EditorEngine.h"
#include "CoreUObject/Reflection/Cast.h"

namespace Editor {

    Editor::UEditorEngine* UEditorSubsystem::GetEditorEngine() const {
        return CoreUObject::Cast<Editor::UEditorEngine>(GetOuter());
    }

}
