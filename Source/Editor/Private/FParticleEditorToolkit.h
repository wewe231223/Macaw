/**
 * @file
 * @brief 파티클 편집기 작업 사본, 미리보기와 모듈 편집 명령을 선언합니다.
 * @ingroup Editor
 */

#pragma once

#include "FAssetEditorToolkit.h"
#include "Editor/FAssetPicker.h"
#include "Editor/Widget/FCurveEditorWidget.h"
#include "Viewer/FAssetViewer.h"

#include <array>
#include <functional>
#include <optional>

namespace Asset {
    class FAssetManager;
}

namespace CoreUObject {
    class FProperty;
    class UClass;
    class UObject;
}

namespace Engine {
    class UParticleEmitter;
    class UParticleLODLevel;
    class UParticleModule;
    class UParticleSystem;
}

namespace Editor {

    class FEditorAssetCatalog;
    class FAssetThumbnailCache;
    class FEditorContext;
    class FParticleEditorPreview;

    /** @brief 파티클 시스템의 이미터 목록, 속성 및 미리 보기를 편집합니다. */
    class FParticleEditorToolkit final : public Editor::FAssetEditorToolkit {
    private:
        /** @brief 파티클 편집기에서 디테일 패널에 표시할 대상의 종류입니다. */
        enum class ESelection {
            System, ///< 파티클 시스템 전체 설정을 선택했습니다.
            Emitter, ///< 에미터 설정을 선택했습니다.
            Required, ///< 현재 LOD의 필수 모듈을 선택했습니다.
            Spawn, ///< 현재 LOD의 파티클 생성 모듈을 선택했습니다.
            TypeData, ///< 현재 LOD의 렌더 유형 모듈을 선택했습니다.
            Module ///< LOD의 일반 모듈 목록에서 하나를 선택했습니다.
        };

    public:
        /**
         * @brief 전달받은 컨텍스트 정보로 파티클 에디터 툴킷을 초기화합니다.
         * @param Context 처리에 사용할 컨텍스트입니다.
         * @param Path 작업 대상 경로입니다.
         * @param Catalog 처리에 사용할 카탈로그입니다.
         * @param Thumbnails 처리에 사용할 썸네일 목록입니다.
         * @param Messages 처리에 사용할 메시지 목록입니다.
         */
        FParticleEditorToolkit(Editor::FEditorContext& Context, const std::filesystem::path& Path, Editor::FEditorAssetCatalog& Catalog, Editor::FAssetThumbnailCache& Thumbnails, Editor::FMessageBox& Messages);

        /** @brief 파티클 에디터 툴킷의 수명을 종료합니다. */
        ~FParticleEditorToolkit() override;

    public:
        /**
         * @brief 파티클 에디터 툴킷을 엽니다.
         * @param Asset 처리에 사용할 에셋입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool Open(Engine::UParticleSystem& Asset, Core::FString& Error);
        void CloseRetired(const std::filesystem::path& Absolute) override;
        /**
         * @brief 닫기 확인창을 반환합니다.
         * @return 닫기 확인창 값입니다. 결과가 없으면 빈 값입니다.
         */
        std::optional<Editor::FMessageBox::FSavePrompt> GetClosePrompt() override;

    private:
        void UpdateEditor(float DeltaTime) override;
        void HandleCommands() override;
        /**
         * @brief 닫기를 요청합니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool RequestClose();
        /**
         * @brief 파티클 에디터 툴킷을 저장합니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool Save();
        /**
         * @brief 파티클 에디터 툴킷에서 계산하거나 보관한 다시 로드를 반환합니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool Reload(Core::FString& Error);
        /** @brief 제목을 갱신합니다. */
        void UpdateTitle();
        /** @brief 파티클 에디터 툴킷의 재시작 미리 보기 동작을 처리합니다. */
        void RestartPreview();
        /** @brief 변경 사항을 표시합니다. */
        void MarkDirty();
        /** @brief 커브 선택을 초기 상태로 되돌립니다. */
        void ResetCurveSelection();
        /**
         * @brief 파티클 에디터 툴킷을 선택합니다.
         * @param Selection 처리에 사용할 선택입니다.
         * @param Module 처리에 사용할 모듈입니다.
         */
        void Select(Editor::FParticleEditorToolkit::ESelection Selection, Index_t Module = 0);
        /**
         * @brief 이미터를 선택합니다.
         * @param Emitter 처리에 사용할 이미터입니다.
         * @param Selection 처리에 사용할 선택입니다.
         * @param Module 처리에 사용할 모듈입니다.
         */
        void SelectEmitter(Index_t Emitter, Editor::FParticleEditorToolkit::ESelection Selection, Index_t Module = 0);
        /**
         * @brief 이미터를 반환합니다.
         * @return 이미터의 주소입니다.
         */
        Engine::UParticleEmitter* GetEmitter() const;
        /**
         * @brief 레벨을 반환합니다.
         * @return 레벨의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        Engine::UParticleLODLevel* GetLevel() const;
        /**
         * @brief 레벨을 반환합니다.
         * @param Emitter 처리에 사용할 이미터입니다.
         * @return 레벨의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        Engine::UParticleLODLevel* GetLevel(Engine::UParticleEmitter& Emitter) const;
        /**
         * @brief 선택 객체를 반환합니다.
         * @return 선택 객체의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        CoreUObject::UObject* GetSelectedObject() const;

        /**
         * @brief 레이아웃을 빌드합니다.
         * @param DockSpace 처리에 사용할 도킹 공간입니다.
         */
        void BuildLayout(Uint32 DockSpace);
        /** @brief 툴바를 그립니다. */
        void DrawToolbar();
        /** @brief LOD 제어 목록을 그립니다. */
        void DrawLODControls();
        /** @brief LOD 거리를 그립니다. */
        void DrawLODDistance();
        /** @brief 미리 보기를 그립니다. */
        void DrawPreview();
        /** @brief 미리 보기 제어 목록을 그립니다. */
        void DrawPreviewControls();
        /** @brief 이미터 목록을 그립니다. */
        void DrawEmitters();
        /**
         * @brief 이미터를 그립니다.
         * @param Index 처리에 사용할 인덱스입니다.
         * @param Emitter 처리에 사용할 이미터입니다.
         * @param Command 처리한 명령을 기록할 인수입니다.
         */
        void DrawEmitter(Index_t Index, Engine::UParticleEmitter& Emitter, std::function<void()>& Command);
        /**
         * @brief 모듈 행을 그립니다.
         * @param Emitter 처리에 사용할 이미터입니다.
         * @param Selection 처리에 사용할 선택입니다.
         * @param Index 처리에 사용할 인덱스입니다.
         * @param Module 처리에 사용할 모듈입니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Accent 처리에 사용할 Accent입니다.
         * @param ToggleEnabled 토글 활성화 여부를 지정합니다.
         */
        void DrawModuleRow(Index_t Emitter, Editor::FParticleEditorToolkit::ESelection Selection, Index_t Index, Engine::UParticleModule* Module, const char* Label, Uint32 Accent, bool ToggleEnabled);
        /**
         * @brief 모듈 메뉴를 그립니다.
         * @param Emitter 처리에 사용할 이미터입니다.
         * @param Level 처리에 사용할 레벨입니다.
         */
        void DrawModuleMenu(Index_t Emitter, const Engine::UParticleLODLevel& Level);
        /** @brief 상세 정보를 그립니다. */
        void DrawDetails();
        /** @brief 커브를 그립니다. */
        void DrawCurve();
        /**
         * @brief 커브 트랙이 있는지 확인합니다.
         * @param Object 처리에 사용할 객체입니다.
         * @return 커브 트랙이 있으면 true입니다.
         */
        bool HasCurveTrack(const CoreUObject::UObject& Object) const;
        /**
         * @brief 속성을 그립니다.
         * @param Object 처리에 사용할 객체입니다.
         * @param Property 처리에 사용할 속성입니다.
         * @return 호출 중 편집 값이나 상태가 바뀌었으면 true입니다.
         */
        bool DrawProperty(void* Object, const CoreUObject::FProperty& Property);
        /**
         * @brief 분포를 그립니다.
         * @param Object 처리에 사용할 객체입니다.
         * @param Property 처리에 사용할 속성입니다.
         * @return 호출 중 편집 값이나 상태가 바뀌었으면 true입니다.
         */
        bool DrawDistribution(void* Object, const CoreUObject::FProperty& Property);
        /**
         * @brief 배열을 그립니다.
         * @param Object 처리에 사용할 객체입니다.
         * @param Property 처리에 사용할 속성입니다.
         * @return 호출 중 편집 값이나 상태가 바뀌었으면 true입니다.
         */
        bool DrawArray(void* Object, const CoreUObject::FProperty& Property);

        /** @brief 이미터를 추가합니다. */
        void AddEmitter();
        /** @brief 이미터를 제거합니다. */
        void RemoveEmitter();
        /**
         * @brief 이미터를 이동합니다.
         * @param Target 처리에 사용할 대상입니다.
         */
        void MoveEmitter(Index_t Target);
        /**
         * @brief 타입 데이터를 설정합니다.
         * @param Class 처리에 사용할 클래스입니다.
         */
        void SetTypeData(const CoreUObject::UClass* Class);
        /**
         * @brief 모듈을 추가합니다.
         * @param Class 처리에 사용할 클래스입니다.
         */
        void AddModule(const CoreUObject::UClass& Class);
        /** @brief 모듈을 제거합니다. */
        void RemoveModule();
        /**
         * @brief 모듈을 이동합니다.
         * @param Target 처리에 사용할 대상입니다.
         */
        void MoveModule(Index_t Target);
        /**
         * @brief 파티클 에디터 툴킷의 변경 LOD 동작을 처리합니다.
         * @param Target 처리에 사용할 대상입니다.
         */
        void ChangeLOD(Index_t Target);

    private:
        /** @brief 컨텍스트입니다. */
        Editor::FEditorContext& mContext;
        /** @brief 에셋 목록입니다. */
        Asset::FAssetManager& mAssets;
        /** @brief 카탈로그입니다. */
        Editor::FEditorAssetCatalog& mCatalog;
        /** @brief 썸네일 목록입니다. */
        Editor::FAssetThumbnailCache& mThumbnails;
        /** @brief 메시지 목록입니다. */
        Editor::FMessageBox& mMessages;
        /** @brief 파티클 에디터 툴킷에 사용하는 선택기입니다. */
        Editor::FAssetPicker mPicker{};

        /** @brief 파티클 에디터 툴킷에서 수명을 관리하는 Working 복사 객체입니다. */
        std::unique_ptr<Engine::UParticleSystem> mWorkingCopy{};
        /** @brief 파티클 에디터 툴킷에 사용하는 뷰어입니다. */
        Viewer::FAssetViewer mViewer;
        /** @brief 미리 보기에 접근하는 포인터입니다. */
        Editor::FParticleEditorPreview* mPreview{};
        /** @brief 파티클 에디터 툴킷에 사용하는 오류 문자열입니다. */
        Core::FString mError{};

        /** @brief 파티클 에디터 툴킷에 사용하는 선택입니다. */
        Editor::FParticleEditorToolkit::ESelection mSelection{Editor::FParticleEditorToolkit::ESelection::System};
        /** @brief 파티클 에디터 툴킷에 사용하는 이미터입니다. */
        Index_t mEmitter{};
        /** @brief 파티클 에디터 툴킷에 사용하는 LOD입니다. */
        Index_t mLOD{};
        /** @brief 파티클 에디터 툴킷에 사용하는 모듈입니다. */
        Index_t mModule{};
        /** @brief 파티클 에디터 툴킷에서 사용하는 상세 정보 필터 목록입니다. */
        std::array<char, 128> mDetailsFilter{};
        /** @brief 커브 속성에 접근하는 포인터입니다. */
        const CoreUObject::FProperty* mCurveProperty{};
        /** @brief 커브 축입니다. */
        Int32 mCurveAxis{};
        /** @brief 커브 에디터입니다. */
        Editor::FCurveEditorWidget mCurveEditor{"Curve Editor"};

        /** @brief 파티클 에디터 툴킷에 사용하는 속력입니다. */
        float mSpeed{1.0f};
        /** @brief 맞추기 지연입니다. */
        float mFitDelay{};
        /** @brief 일시 정지 여부를 나타냅니다. */
        bool mPaused{};
        /** @brief Orbit 여부를 나타냅니다. */
        bool mOrbit{};
        /** @brief 단계 Requested 여부를 나타냅니다. */
        bool mStepRequested{};
        /** @brief 재시작 필요한지 나타냅니다. */
        bool mNeedsRestart{};
        /** @brief 맞추기 필요한지 나타냅니다. */
        bool mNeedsFit{true};
        /** @brief 격자 표시할지 지정합니다. */
        bool mShowGrid{true};
        /** @brief 원점 표시할지 지정합니다. */
        bool mShowOrigin{};
        /** @brief 경계 표시할지 지정합니다. */
        bool mShowBounds{};
        /** @brief Scroll 대상 이미터 여부를 나타냅니다. */
        bool mScrollToEmitter{};
        /** @brief 변경 사항 여부를 나타냅니다. */
        bool mDirty{};
    };

}
