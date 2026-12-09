/**
 * @file
 * @brief 수치형 속성의 표시, 입력 및 변경 전달을 처리합니다.
 * @ingroup Editor
 */

#pragma once

#include "Editor/Widget/FEditorWidget.h"

#include <imgui.h>
#include <span>

namespace Editor {
    /** @brief 수치형 속성의 표시, 입력 및 변경 전달을 처리합니다. */
    class FEditorNumberInputWidget final : public Editor::FEditorWidget {
    private:
        /**
         * @brief 전달받은 레이블 정보로 에디터 번호 입력 위젯을 초기화합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Values 처리에 사용할 값 목록입니다.
         * @param Type 처리에 사용할 타입입니다.
         * @param Count 처리에 사용할 개수입니다.
         * @param Format 처리에 사용할 형식입니다.
         */
        FEditorNumberInputWidget(const char* Label, void* Values, ImGuiDataType Type, int Count, const char* Format);

    public:
        /**
         * @brief 에디터 번호 입력 위젯의 편집 값 동작을 처리합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Value 처리에 사용할 값입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool EditValue(const char* Label, Int32& Value);
        /**
         * @brief 에디터 번호 입력 위젯의 편집 값 동작을 처리합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Values 처리에 사용할 값 목록입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool EditValue(const char* Label, std::span<Int32> Values);
        /**
         * @brief 에디터 번호 입력 위젯에서 계산하거나 보관한 편집 값을 반환합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Values 처리에 사용할 값 목록입니다.
         * @param Format 처리에 사용할 형식입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool EditValue(const char* Label, std::span<float> Values, const char* Format = "%.3f");

    private:
        void DrawContent(float DeltaTime) override;

    private:
        /** @brief 에디터 번호 입력 위젯에 사용하는 레이블 문자열입니다. */
        Core::FString mLabel{};
        /** @brief 값 목록에 접근하는 포인터입니다. */
        void* mValues{};
        /** @brief 에디터 번호 입력 위젯에 사용하는 타입입니다. */
        ImGuiDataType mType{};
        /** @brief 에디터 번호 입력 위젯에 사용하는 개수입니다. */
        int mCount{};
        /** @brief 형식에 접근하는 포인터입니다. */
        const char* mFormat{};
        /** @brief 변경 사항 여부를 나타냅니다. */
        bool mChanged{};
    };
}
