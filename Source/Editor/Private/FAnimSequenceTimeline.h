/**
 * @file FAnimSequenceTimeline.h
 * @brief 시퀀스의 프레임 눈금, 탐색 구간과 재생 조작 UI를 관리합니다.
 * @ingroup Editor
 */

#pragma once

#include "Core/Types.h"

namespace Asset {
    struct FAnimNotifyEvent;
    class UAnimSequence;
}

namespace Viewer {
    class FAnimationViewerContent;
}

namespace Editor {

    /**
     * @brief 시퀀스의 프레임 눈금, 탐색 구간과 재생 조작 UI를 관리합니다.
     * @ingroup Editor
     */
    class FAnimSequenceTimeline {
    public:

        /**
         * @brief 빈 시퀀스의 타임라인 표시 범위를 구성합니다.
         */
        FAnimSequenceTimeline();

        /**
         * @brief 객체의 수명을 끝내고 소유한 리소스를 정리합니다.
         */
        ~FAnimSequenceTimeline();

    public:

        /**
         * @brief 시퀀스 길이와 프레임률로 타임라인 범위·리비전을 초기화합니다.
         * @param Sequence 시간 범위와 프레임률을 제공하는 시퀀스입니다.
         */
        void Reset(const Asset::UAnimSequence& Sequence);

        /**
         * @brief 시간 눈금, 현재 프레임과 재생 조작 막대를 표시합니다.
         * @param Preview 재생·포즈를 조작할 애니메이션 뷰어 콘텐츠입니다.
         * @param Sequence 시간 범위와 프레임률을 제공하는 시퀀스입니다.
         * @param Height 출력 또는 UI 영역의 높이(픽셀)입니다.
         * @param CanEdit 가능 여부 편집 여부를 지정합니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 호출 중 편집 값이나 상태가 바뀌었으면 true입니다.
         */
        bool Draw(Viewer::FAnimationViewerContent& Preview, Asset::UAnimSequence& Sequence, float Height, bool CanEdit, Core::FString& Error);

        /**
         * @brief 재생을 정지하고 지정 방향으로 시퀀스 한 프레임을 이동합니다.
         * @param Preview 재생·포즈를 조작할 애니메이션 뷰어 콘텐츠입니다.
         * @param Sequence 시간 범위와 프레임률을 제공하는 시퀀스입니다.
         * @param Direction 음수는 이전, 양수는 다음 프레임입니다.
         */
        void StepFrame(Viewer::FAnimationViewerContent& Preview, const Asset::UAnimSequence& Sequence, Int32 Direction);

    private:

        /**
         * @brief 프레임 눈금과 현재 시각을 표시하고 스크러빙 입력을 처리합니다.
         * @param Preview 재생·포즈를 조작할 애니메이션 뷰어 콘텐츠입니다.
         * @param Sequence 시간 범위와 프레임률을 제공하는 시퀀스입니다.
         * @param Height 출력 또는 UI 영역의 높이(픽셀)입니다.
         * @param CanEdit 가능 여부 편집 여부를 지정합니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 호출 중 편집 값이나 상태가 바뀌었으면 true입니다.
         */
        bool DrawTimeArea(Viewer::FAnimationViewerContent& Preview, Asset::UAnimSequence& Sequence, float Height, bool CanEdit, Core::FString& Error);

        /**
         * @brief 노티파이 트랙을 그립니다.
         * @param Sequence 처리에 사용할 순번입니다.
         * @param CanEdit 가능 여부 편집 여부를 지정합니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool DrawNotifyTrack(Asset::UAnimSequence& Sequence, bool CanEdit, Core::FString& Error);
        /**
         * @brief 노티파이 제어 목록을 그립니다.
         * @param Sequence 처리에 사용할 순번입니다.
         * @param Position 처리에 사용할 위치입니다.
         * @param CanEdit 가능 여부 편집 여부를 지정합니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 호출 중 편집 값이나 상태가 바뀌었으면 true입니다.
         */
        bool DrawNotifyControls(Asset::UAnimSequence& Sequence, double Position, bool CanEdit, Core::FString& Error);
        /**
         * @brief 노티파이를 선택합니다.
         * @param Sequence 처리에 사용할 순번입니다.
         * @param Index 처리에 사용할 인덱스입니다.
         */
        void SelectNotify(const Asset::UAnimSequence& Sequence, Int32 Index);
        /**
         * @brief 노티파이를 확정합니다.
         * @param Sequence 처리에 사용할 순번입니다.
         * @param Notify 처리에 사용할 노티파이입니다.
         * @param Replace 교체 여부를 지정합니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool CommitNotify(Asset::UAnimSequence& Sequence, Asset::FAnimNotifyEvent Notify, bool Replace, Core::FString& Error);

        /**
         * @brief 처음·끝·프레임 이동, 순·역재생과 반복 조작 UI를 표시합니다.
         * @param Preview 재생·포즈를 조작할 애니메이션 뷰어 콘텐츠입니다.
         * @param Sequence 시간 범위와 프레임률을 제공하는 시퀀스입니다.
         */
        void DrawTransportBar(Viewer::FAnimationViewerContent& Preview, const Asset::UAnimSequence& Sequence);

    private:

        /**
         * @brief 타임라인 표시 범위의 마지막 프레임입니다.
         */
        Int32 mEndFrame{1};

        /**
         * @brief 타임라인 상태를 초기화할 때 위젯 ID를 갱신하는 세대 번호입니다.
         */
        Uint32 mSequenceRevision{};

        /** @brief 선택 노티파이입니다. */
        Int32 mSelectedNotify{ -1 };
        /** @brief 애니메이션시퀀스 타임라인에 사용하는 노티파이 이름 문자열입니다. */
        Core::FString mNotifyName{};
        /** @brief Dragging 노티파이 여부를 나타냅니다. */
        bool mDraggingNotify{};
        /** @brief 노티파이 드래그 시작 프레임입니다. */
        Int32 mNotifyDragStartFrame{};
        /** @brief 노티파이 드래그 프레임 너비입니다. */
        float mNotifyDragFrameWidth{};
    };

}
