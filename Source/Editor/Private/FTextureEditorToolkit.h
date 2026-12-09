/**
 * @file FTextureEditorToolkit.h
 * @brief 텍스처 정보를 표시하고 이미지 미리 보기를 제공하는 에셋 툴킷입니다.
 * @ingroup Editor
 */

#pragma once

#include "FAssetEditorToolkit.h"
#include "CoreUObject/TObjectRef.h"
#include <d3d11.h>
#include <imgui.h>
#include <memory>
#include <wrl/client.h>

namespace Asset {
    class UTexture2D;
}

namespace DirectX {
    class ScratchImage;
}

/** @brief ImGui 관련 타입과 연산을 묶습니다. */
namespace ImGui {
    class ImageEditor;
}

/** @brief ImGui Tex 검사 관련 타입과 연산을 묶습니다. */
namespace ImGuiTexInspect {
    struct Context;
    struct FCanvasView;
}

namespace Editor {
    class FEditorContext;
}

namespace Editor {

    /**
     * @brief 텍스처 정보를 표시하고 이미지 미리 보기를 제공하는 에셋 툴킷입니다.
     */
    class FTextureEditorToolkit : public Editor::FAssetEditorToolkit {

    private:
        /** @brief 이미지 캔버스 위에서 포인터 입력이 수행할 편집 동작입니다. */
        enum class ECanvasTool : Uint8 {
            Select, ///< 사각형 픽셀 영역을 선택합니다.
            Fill, ///< 선택 레이어에서 픽셀 영역을 색으로 채웁니다.
            Brush, ///< 선택 레이어에 브러시로 색을 칠합니다.
            Eraser, ///< 선택 레이어의 픽셀을 투명하게 지웁니다.
            Hand, ///< 그리기 영역에서 이미지의 표시 위치를 이동합니다.
            Zoom ///< 이미지의 표시 배율을 조절합니다.
        };

        /** @brief 캔버스 그리기가 적용할 표시 배율 맞춤 요청입니다. */
        enum class EZoomRequest : Uint8 {
            None, ///< 보류 중인 크기 맞춤 요청이 없습니다.
            Fit, ///< 전체 이미지를 캔버스 안에 맞춥니다.
            FitWidth, ///< 이미지의 가로 폭을 캔버스 폭에 맞춥니다.
            FitHeight ///< 이미지의 세로 높이를 캔버스 높이에 맞춥니다.
        };

        /** @brief 이미지 미리보기에 표시할 색상 또는 투명도 채널입니다. */
        enum class EChannelView {
            RGBA = -1, ///< 색상과 알파를 포함한 일반 합성 결과를 표시합니다.
            Red, ///< 레드 채널을 따로 표시합니다.
            Green, ///< 그린 채널을 따로 표시합니다.
            Blue, ///< 블루 채널을 따로 표시합니다.
            Alpha ///< 알파 채널을 따로 표시합니다.
        };

        /** @brief 텍스처 레이어 구성과 편집 상태를 보관합니다. */
        struct FLayerState {
            /** @brief 레이어 상태에 사용하는 이름 문자열입니다. */
            Core::FString mName{};

            /** @brief 픽셀 해시입니다. */
            std::size_t mPixelHash{};
            /** @brief 레이어 상태에 사용하는 너비입니다. */
            int mWidth{};
            /** @brief 레이어 상태에 사용하는 높이입니다. */
            int mHeight{};
            /** @brief 채널 목록입니다. */
            int mChannels{};

            /** @brief 표시 여부를 나타냅니다. */
            bool mVisible{true};

            /**
             * @brief 레이어 상태의 값을 피연산자와 비교합니다.
             * @param Other 연산에 사용할 피연산자입니다.
             * @return 두 값의 비교 결과입니다.
             */
            bool operator==(const FLayerState& Other) const = default;
        };

        /** @brief 텍스처 합성에 사용할 레이어의 픽셀과 표시 설정을 담습니다. */
        struct FLayer {
            /** @brief 레이어에서 수명을 관리하는 에디터 객체입니다. */
            std::unique_ptr<ImGui::ImageEditor> mEditor{};
            /** @brief 레이어에 사용하는 상태입니다. */
            FLayerState mState{};
            /** @brief 선택 표시 리비전입니다. */
            Uint64 mCheckedRevision{};
        };

        /** @brief 텍스처 브러시 스트로크가 변경한 픽셀을 추적합니다. */
        struct FLayerStroke {
            /** @brief 픽셀 목록에 접근하는 포인터입니다. */
            const Uint8* mPixels{};

            /** @brief 레이어 스트로크의 X 성분입니다. */
            int mX{};
            /** @brief 레이어 스트로크의 Y 성분입니다. */
            int mY{};
            /** @brief 레이어 스트로크에 사용하는 너비입니다. */
            int mWidth{};
            /** @brief 레이어 스트로크에 사용하는 높이입니다. */
            int mHeight{};
        };

        struct FNativeImage;

        /** @brief 텍스처 편집에서 픽셀 변경을 기록하는 단위입니다. */
        struct FPixelEdit {
            /** @brief 픽셀 편집의 X 성분입니다. */
            int mX{};
            /** @brief 픽셀 편집의 Y 성분입니다. */
            int mY{};
            /** @brief Before입니다. */
            ImVec4 mBefore{};
            /** @brief After입니다. */
            ImVec4 mAfter{};
        };

    public:
        /**
         * @brief FTextureEditorToolkit의 초기 상태와 전달받은 의존성을 구성합니다.
         * @param[in] Context 편집 대상과 공유 서비스를 제공하는 에디터 컨텍스트의 비소유 주소입니다.
         * @param[in] Path 대상 에셋 또는 콘텐츠 경로입니다.
         * @param[in] Texture 미리 보기에 사용할 텍스처 또는 D3D11 텍스처 뷰입니다.
         * @param Messages 처리에 사용할 메시지 목록입니다.
         */
        FTextureEditorToolkit(Editor::FEditorContext* Context, const std::filesystem::path& Path, Asset::UTexture2D* Texture, Editor::FMessageBox& Messages);

        /**
         * @brief 객체를 소멸하고 소유 멤버와 연결 상태를 정리합니다.
         */
        ~FTextureEditorToolkit() override;

    public:
        /**
         * @brief 닫기 확인창을 반환합니다.
         * @return 닫기 확인창 값입니다. 결과가 없으면 빈 값입니다.
         */
        std::optional<Editor::FMessageBox::FSavePrompt> GetClosePrompt() override;

    private:
        /**
         * @brief 텍스처 탭 이름을 갱신하고 텍스처나 GPU 리소스가 없으면 탭을 닫습니다.
         * @param[in] DeltaTime 이전 프레임 이후 경과한 시간이며 단위는 초입니다.
         */
        void UpdateEditor(float DeltaTime) override;

        /**
         * @brief 에셋 또는 프로젝트의 미리 보기 이미지를 표시합니다.
         */
        void DrawPreview();
        /** @brief 명령 목록을 그립니다. */
        void DrawCommands();
        /** @brief 채널 버튼 목록을 그립니다. */
        void DrawChannelButtons();
        /** @brief 파일 메뉴를 그립니다. */
        void DrawFileMenu();
        /**
         * @brief 편집 명령 목록을 그립니다.
         * @param Enabled 이 기능의 활성화 여부입니다.
         */
        void DrawEditCommands(bool Enabled);
        /** @brief 확대 배율 메뉴를 그립니다. */
        void DrawZoomMenu();
        /**
         * @brief 도구 목록을 그립니다.
         * @param ReadOnly 읽기 전용 여부를 지정합니다.
         * @param Horizontal 가로 여부를 지정합니다.
         */
        void DrawTools(bool ReadOnly, bool Horizontal);
        /**
         * @brief 도구 Options를 그립니다.
         * @param ReadOnly 읽기 전용 여부를 지정합니다.
         */
        void DrawToolOptions(bool ReadOnly);
        /**
         * @brief Toolbox를 그립니다.
         * @param Size 처리에 사용할 크기입니다.
         * @param ReadOnly 읽기 전용 여부를 지정합니다.
         * @param Horizontal 가로 여부를 지정합니다.
         */
        void DrawToolbox(const ImVec2& Size, bool ReadOnly, bool Horizontal);
        /**
         * @brief 작업 공간을 그립니다.
         * @param Available 처리에 사용할 Available입니다.
         * @param ReadOnly 읽기 전용 여부를 지정합니다.
         */
        void DrawWorkspace(const ImVec2& Available, bool ReadOnly);
        /**
         * @brief 캔버스 영역을 그립니다.
         * @param Size 처리에 사용할 크기입니다.
         * @param ReadOnly 읽기 전용 여부를 지정합니다.
         */
        void DrawCanvasArea(const ImVec2& Size, bool ReadOnly);
        /**
         * @brief 캔버스를 그립니다.
         * @param Size 처리에 사용할 크기입니다.
         * @param ReadOnly 읽기 전용 여부를 지정합니다.
         */
        void DrawCanvas(const ImVec2& Size, bool ReadOnly);
        /**
         * @brief 캔버스 상태를 그립니다.
         * @param ReadOnly 읽기 전용 여부를 지정합니다.
         */
        void DrawCanvasStatus(bool ReadOnly);
        /**
         * @brief 캔버스 이미지를 그립니다.
         * @param View 처리에 사용할 뷰입니다.
         * @param Stroke 처리에 사용할 스트로크입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool DrawCanvasImage(ImGuiTexInspect::FCanvasView View, const FLayerStroke& Stroke);
        /**
         * @brief 속성 목록을 그립니다.
         * @param ReadOnly 읽기 전용 여부를 지정합니다.
         */
        void DrawProperties(bool ReadOnly);
        /** @brief 레이어 목록을 그립니다. */
        void DrawLayers();
        /** @brief 에셋 속성 목록을 그립니다. */
        void DrawAssetProperties();
        /** @brief 인스펙터 Options를 그립니다. */
        void DrawInspectorOptions();

        /**
         * @brief 편집 활성 레이어 조건을 충족하는지 확인합니다.
         * @return 편집 활성 레이어 조건을 만족하면 true입니다.
         */
        bool CanEditActiveLayer() const;
        /**
         * @brief 합성이 필요한 시점인지 확인합니다.
         * @return 합성 조건을 만족하면 true입니다.
         */
        bool NeedsComposite() const;
        /**
         * @brief 레이어를 선택합니다.
         * @param Index 처리에 사용할 인덱스입니다.
         */
        void SelectLayer(std::size_t Index);
        /** @brief 레이어를 추가합니다. */
        void AddLayer();
        /** @brief 레이어를 제거합니다. */
        void RemoveLayer();
        /**
         * @brief 레이어를 이동합니다.
         * @param Offset 처리에 사용할 오프셋입니다.
         */
        void MoveLayer(int Offset);
        /**
         * @brief 레이어 목록을 초기 상태로 되돌립니다.
         * @param Editor 소유권을 전달할 에디터 객체입니다.
         */
        void ResetLayers(std::unique_ptr<ImGui::ImageEditor> Editor);
        /**
         * @brief 레이어 목록을 읽어 들입니다.
         * @param Data 처리에 사용할 데이터입니다.
         * @param Width 처리에 사용할 너비입니다.
         * @param Height 처리에 사용할 높이입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool LoadLayers(const Core::FString& Data, int Width, int Height);
        /**
         * @brief 레이어 목록을 저장합니다.
         * @param Data 처리에 사용할 데이터입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SaveLayers(Core::FString& Data) const;
        /** @brief 텍스처 에디터 툴킷의 Record 저장된 레이어 목록 동작을 처리합니다. */
        void RecordSavedLayers();
        /**
         * @brief 합성 픽셀 목록을 빌드합니다.
         * @param Stroke 처리에 사용할 스트로크입니다.
         * @param Top 처리에 사용할 위입니다.
         * @param Bottom 처리에 사용할 아래입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool BuildCompositePixels(const FLayerStroke& Stroke, int Top, int Bottom);
        /**
         * @brief 합성 뷰를 준비합니다.
         * @param Stroke 처리에 사용할 스트로크입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool PrepareCompositeView(const FLayerStroke& Stroke);
        /**
         * @brief 합성 이미지를 읽습니다.
         * @param Image 처리에 사용할 이미지입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool ReadCompositeImage(DirectX::ScratchImage& Image);

        /**
         * @brief 인스펙터 텍스처를 준비합니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool PrepareInspectorTexture();
        /**
         * @brief Floating 이미지를 설정합니다.
         * @param Pixels 처리에 사용할 픽셀 목록입니다.
         * @param FromAsset 시작 에셋 여부를 지정합니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetFloatingImage(DirectX::ScratchImage& Pixels, bool FromAsset);
        /** @brief 픽셀 에디터를 그립니다. */
        void DrawPixelEditor();
        /** @brief 텍스처 에디터 툴킷의 편집 픽셀 동작을 처리합니다. */
        void EditPixel();
        /** @brief 텍스처 에디터 툴킷의 실행취소 픽셀 편집 동작을 처리합니다. */
        void UndoPixelEdit();
        /** @brief 텍스처 에디터 툴킷의 다시실행 픽셀 편집 동작을 처리합니다. */
        void RedoPixelEdit();
        /** @brief Floating 이미지를 초기 상태로 되돌립니다. */
        void ResetFloatingImage();
        /**
         * @brief 텍스처 용 편집을 읽어 들입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool LoadTextureForEditing();
        /**
         * @brief 텍스처를 저장합니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SaveTexture();
        /**
         * @brief 에셋 포함 샘플러를 저장합니다.
         * @param Updated 처리한 갱신됨을 기록할 인수입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SaveAssetWithSampler(Asset::UTexture2D* Updated);
        /**
         * @brief 샘플러 Changes가 있는지 확인합니다.
         * @return 샘플러 Changes가 있으면 true입니다.
         */
        bool HasSamplerChanges() const;
        /** @brief 이미지를 엽니다. */
        void OpenImage();
        /** @brief 텍스처 에디터 툴킷의 다시 로드 이미지 동작을 처리합니다. */
        void ReloadImage();
        /**
         * @brief 이미지를 읽어 들입니다.
         * @param Path 작업 대상 경로입니다.
         */
        void LoadImage(const std::filesystem::path& Path);
        /**
         * @brief 아카이브를 엽니다.
         * @param Path 작업 대상 경로입니다.
         */
        void OpenArchive(const std::filesystem::path& Path);
        /** @brief 아카이브 선택기를 그립니다. */
        void DrawArchivePicker();
        /**
         * @brief 아카이브 이미지를 읽어 들입니다.
         * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
         * @param Entries 처리에 사용할 Entries입니다.
         * @param Index 처리에 사용할 인덱스입니다.
         */
        void LoadArchiveImage(const std::filesystem::path& Archive, const Core::TArray<Core::FString>& Entries, std::size_t Index);
        /** @brief 이미지를 내보냅니다. */
        void ExportImage();
        /**
         * @brief 텍스처 에디터 툴킷의 Browse 이미지 동작을 처리합니다.
         * @param Offset 처리에 사용할 오프셋입니다.
         */
        void BrowseImage(int Offset);
        /** @brief 편집 상태를 갱신합니다. */
        void RefreshEditState();
        /**
         * @brief 탭 닫기를 요청합니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool RequestTabClose();
        /**
         * @brief 텍스처 에디터 툴킷의 확인 교체 동작을 처리합니다.
         * @param Action 동작 단계에서 호출할 함수입니다.
         */
        void ConfirmReplace(std::function<void()> Action);

    private:
        /**
         * @brief 편집 대상과 공유 서비스에 접근하는 에디터 컨텍스트의 비소유 주소입니다.
         */
        Editor::FEditorContext* mContext{};
        /** @brief 메시지 목록입니다. */
        Editor::FMessageBox& mMessages;

        /**
         * @brief 현재 미리 보는 텍스처의 비소유 주소입니다.
         */
        CoreUObject::TObjectRef<Asset::UTexture2D> mPreviewTexture{};
        /** @brief 주소 U입니다. */
        int mAddressU{};
        /** @brief 주소 V입니다. */
        int mAddressV{};
        /** @brief 샘플러 sRGB 여부를 나타냅니다. */
        bool mSamplerSRGB{};

        /**
         * @brief 텍스처 이미지의 확대·이동·표시를 담당하는 뷰어입니다.
         */
        std::unique_ptr<FNativeImage> mSavedImage{};
        /** @brief 텍스처 에디터 툴킷에서 수명을 관리하는 Floating 이미지 객체입니다. */
        std::unique_ptr<FNativeImage> mFloatingImage{};
        /** @brief 인스펙터 컨텍스트에 접근하는 포인터입니다. */
        ImGuiTexInspect::Context* mInspectorContext{};

        /** @brief 텍스처 에디터 툴킷에서 사용하는 픽셀 편집 목록입니다. */
        Core::TArray<FPixelEdit> mPixelEdits{};
        /** @brief 픽셀 편집 위치입니다. */
        std::size_t mPixelEditPosition{};
        /** @brief 저장된 픽셀 편집 위치입니다. */
        std::optional<std::size_t> mSavedPixelEditPosition{};
        /** @brief 편집 픽셀 값입니다. */
        ImVec4 mEditPixelValue{};
        /** @brief 편집 픽셀 X입니다. */
        int mEditPixelX{-1};
        /** @brief 편집 픽셀 Y입니다. */
        int mEditPixelY{};

        /** @brief 이미지 에디터에 접근하는 포인터입니다. */
        ImGui::ImageEditor* mImageEditor{};
        /** @brief 텍스처 에디터 툴킷에서 사용하는 레이어 목록입니다. */
        Core::TArray<FLayer> mLayers{};
        /** @brief 텍스처 에디터 툴킷에서 사용하는 저장된 레이어 목록입니다. */
        Core::TArray<FLayerState> mSavedLayers{};

        /** @brief 텍스처 에디터 툴킷에서 사용하는 합성 픽셀 목록입니다. */
        Core::TArray<Uint8> mCompositePixels{};
        /** @brief 합성 뷰입니다. */
        Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> mCompositeView{};
        /** @brief 합성 소스 텍스처입니다. */
        ImTextureID mCompositeSourceTexture{};

        /** @brief 활성 레이어입니다. */
        std::size_t mActiveLayer{};

        /** @brief 합성 너비입니다. */
        int mCompositeWidth{};
        /** @brief 합성 높이입니다. */
        int mCompositeHeight{};
        /** @brief 합성 스트로크 위입니다. */
        int mCompositeStrokeTop{};
        /** @brief 합성 스트로크 아래입니다. */
        int mCompositeStrokeBottom{};

        /** @brief 레이어 문서 여부를 나타냅니다. */
        bool mLayerDocument{};
        /** @brief 레이어 목록 변경 사항 여부를 나타냅니다. */
        bool mLayerListChanged{};

        /** @brief 합성 변경 사항 여부를 나타냅니다. */
        bool mCompositeDirty{true};

        /** @brief 이미지 경로입니다. */
        std::filesystem::path mImagePath{};

        /** @brief 아카이브 경로입니다. */
        std::filesystem::path mArchivePath{};
        /** @brief 텍스처 에디터 툴킷에서 사용하는 아카이브 Entries 목록입니다. */
        Core::TArray<Core::FString> mArchiveEntries{};
        /** @brief 아카이브 인덱스입니다. */
        std::optional<std::size_t> mArchiveIndex{};

        /** @brief 아카이브 선택기 경로입니다. */
        std::filesystem::path mArchivePickerPath{};
        /** @brief 텍스처 에디터 툴킷에서 사용하는 아카이브 선택기 Entries 목록입니다. */
        Core::TArray<Core::FString> mArchivePickerEntries{};

        /** @brief 텍스처 에디터 툴킷에 사용하는 편집 오류 문자열입니다. */
        Core::FString mEditError{};
        /** @brief 텍스처 에디터 툴킷에 사용하는 검사 오류 문자열입니다. */
        Core::FString mInspectError{};

        /** @brief 픽셀 색상입니다. */
        ImVec4 mPixelColor{};
        /** @brief 픽셀 X입니다. */
        int mPixelX{};
        /** @brief 픽셀 Y입니다. */
        int mPixelY{};

        /** @brief Annotation 형식입니다. */
        int mAnnotationFormat{3};
        /** @brief Annotation 한도입니다. */
        int mAnnotationLimit{1000};
        /** @brief 화살표 프리셋입니다. */
        int mArrowPreset{};
        /** @brief 화살표 X입니다. */
        int mArrowX{};
        /** @brief 화살표 Y입니다. */
        int mArrowY{1};

        /** @brief 내보내기 채널 목록입니다. */
        int mExportChannels{};

        /** @brief 화살표 Zero입니다. */
        float mArrowZero[2]{0.5f, 0.5f};
        /** @brief 화살표 스케일입니다. */
        float mArrowScale[2]{1.0f, 1.0f};

        /** @brief 확대 배율 빈도입니다. */
        float mZoomRate{1.3f};
        /** @brief 픽셀 확대 배율입니다. */
        float mPixelZoom{};
        /** @brief Requested 픽셀 스케일입니다. */
        float mRequestedPixelScale{};

        /** @brief Toolbox 너비입니다. */
        float mToolboxWidth{13.0f};
        /** @brief Toolbox 높이입니다. */
        float mToolboxHeight{11.5f};
        /** @brief 속성 목록 너비입니다. */
        float mPropertiesWidth{15.0f};
        /** @brief 속성 목록 높이입니다. */
        float mPropertiesHeight{9.0f};

        /** @brief 텍스처 에디터 툴킷에 사용하는 도구입니다. */
        ECanvasTool mTool{ECanvasTool::Brush};
        /** @brief 확대 배율 요청입니다. */
        EZoomRequest mZoomRequest{EZoomRequest::None};

        /** @brief 변경 사항 여부를 나타냅니다. */
        bool mDirty{};
        /** @brief 저장된 표시할지 지정합니다. */
        bool mShowSaved{};

        /** @brief 채널 뷰입니다. */
        EChannelView mChannelView{EChannelView::RGBA};
        /** @brief 이전 채널 뷰입니다. */
        EChannelView mPreviousChannelView{EChannelView::RGBA};

        /** @brief 속성 목록 표시할지 지정합니다. */
        bool mShowProperties{true};

        /** @brief 픽셀 존재하는지 나타냅니다. */
        bool mHasPixel{};
        /** @brief 인스펙터 뷰 존재하는지 나타냅니다. */
        bool mHasInspectorView{};

        /** @brief 값 목록 표시할지 지정합니다. */
        bool mShowValues{};
        /** @brief 화살표 목록 표시할지 지정합니다. */
        bool mShowArrows{};
        /** @brief 채널 막대 목록 표시할지 지정합니다. */
        bool mShowChannelBars{};
        /** @brief 툴팁 표시할지 지정합니다. */
        bool mShowTooltip{};

        /** @brief 피킹 색상 여부를 나타냅니다. */
        bool mPickingColor{};
        /** @brief Consume 색상 클릭 여부를 나타냅니다. */
        bool mConsumeColorClick{};

        /** @brief Wrap 표시할지 지정합니다. */
        bool mShowWrap{};
        /** @brief Nearest 강제로 적용할지 지정합니다. */
        bool mForceNearest{true};
        /** @brief 스냅 확대 배율 여부를 나타냅니다. */
        bool mSnapZoom{true};
        /** @brief 뒤집기 X 여부를 나타냅니다. */
        bool mFlipX{};
        /** @brief 뒤집기 Y 여부를 나타냅니다. */
        bool mFlipY{};

        /** @brief 최적화 RGBA 여부를 나타냅니다. */
        bool mOptimizeRGBA{};

        /** @brief 아카이브 선택기 표시할지 지정합니다. */
        bool mShowArchivePicker{};
    };

}
