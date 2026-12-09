/**
 * @file FEditorSettings.h
 * @brief 에디터 설정의 표시·직렬화·지연 저장과 테마 적용을 관리합니다.
 * @ingroup Editor
 */

#pragma once

#include "Core/Types.h"
#include "FImGuiThemeCatalog.h"
#include <functional>
#include <memory>
#include <unordered_map>
#include <filesystem>

namespace Engine {
    struct FEngineShowFlags;
}

namespace Platform {
    class FWindowsApplication;
}

namespace Serialization {
    class FJsonArchive;
}

namespace Editor {
    struct FGizmoSettings;
    enum class EGizmoSetting;
    enum class EViewportCommand;

    class FEditorContext;
    class FEditorWidget;
    class FEditorViewportClient;
    class FPlayInEditorSession;
    class FEditorViewportLayout;
    class FEditorWorkspace;
    class FEditorTabManager;
    class FEditorDrawerManager;
    class FImGuiUIScale;
}

namespace Editor {

    /**
     * @brief 에디터 설정의 표시·직렬화·지연 저장과 테마 적용을 관리합니다.
     */
    class FEditorSettings {
    private:
        /** @brief 에디터 설정에서 사용하는 Action의 타입 별칭입니다. */
        using FAction = void (Editor::FEditorSettings::*)();
        /** @brief 에디터 설정에서 사용하는 실수 조회함수의 타입 별칭입니다. */
        using FFloatGetter = float (Editor::FEditorSettings::*)() const;
        /** @brief 에디터 설정에서 사용하는 실수 Setter의 타입 별칭입니다. */
        using FFloatSetter = void (Editor::FEditorSettings::*)(float);
        /** @brief 에디터 설정에서 사용하는 불리언 조회함수의 타입 별칭입니다. */
        using FBoolGetter = bool (Editor::FEditorSettings::*)() const;
        /** @brief 에디터 설정에서 사용하는 불리언 Setter의 타입 별칭입니다. */
        using FBoolSetter = void (Editor::FEditorSettings::*)(bool);
        /** @brief 에디터 설정에서 사용하는 텍스트 조회함수의 타입 별칭입니다. */
        using FTextGetter = Core::FString (Editor::FEditorSettings::*)() const;
        /** @brief 에디터 설정에서 사용하는 텍스트 Setter의 타입 별칭입니다. */
        using FTextSetter = void (Editor::FEditorSettings::*)(const Core::FString&);

        /** @brief 에디터 설정에서 사용하는 입력 실수의 타입 별칭입니다. */
        using FInputFloat = float ImGuiIO::*;
        /** @brief 에디터 설정에서 사용하는 뷰포트 실수 조회함수의 타입 별칭입니다. */
        using FViewportFloatGetter = float (Editor::FEditorViewportClient::*)() const;
        /** @brief 에디터 설정에서 사용하는 뷰포트 실수 Setter의 타입 별칭입니다. */
        using FViewportFloatSetter = bool (Editor::FEditorViewportClient::*)(float);
        /** @brief 에디터 설정에서 사용하는 표시 플래그의 타입 별칭입니다. */
        using FShowFlag = bool Engine::FEngineShowFlags::*;

    public:
        /**
         * @brief FEditorSettings의 초기 상태와 전달받은 의존성을 구성합니다.
         * @param[in] Context 편집 대상과 공유 서비스를 제공하는 에디터 컨텍스트의 비소유 주소입니다.
         * @param[in] Platform 창·입력·파일 대화상자를 제공하는 플랫폼 애플리케이션입니다.
         * @param[in] PlaySession PIE 실행과 입력 상태를 제공하는 세션입니다.
         * @param[in] ViewportLayout 뷰포트 분할과 입력을 관리하는 서비스입니다.
         * @param[in] Workspace 주 탭·레벨 패널의 도킹 배치와 포커스 서비스입니다.
         * @param[in] Tabs 탭 등록과 표시 상태를 관리하는 서비스입니다.
         * @param[in] Drawers 드로어의 열기·닫기·도킹을 관리하는 서비스입니다.
         * @param[in] UIScale DPI·글꼴에 따른 에디터 UI 배율 서비스입니다.
         * @param[in] IniPath ImGui 배치 설정 파일 경로입니다.
         */
        FEditorSettings(Editor::FEditorContext* Context, Platform::FWindowsApplication* Platform, Editor::FPlayInEditorSession* PlaySession, Editor::FEditorViewportLayout& ViewportLayout, Editor::FEditorWorkspace& Workspace, Editor::FEditorTabManager& Tabs, Editor::FEditorDrawerManager& Drawers, Editor::FImGuiUIScale& UIScale, Core::FString IniPath);

        /**
         * @brief 객체를 소멸하고 소유 멤버와 연결 상태를 정리합니다.
         */
        ~FEditorSettings();

    public:
        /**
         * @brief 변경된 설정의 저장 지연 시간을 갱신하고 저장 시점에 파일로 기록합니다.
         * @param[in] DeltaTime 이전 프레임 이후 경과한 시간이며 단위는 초입니다.
         */
        void Tick(float DeltaTime);

        /**
         * @brief 변경된 테마·글꼴·UI 배율을 에디터에 적용합니다.
         */
        void ApplyAppearance();

        /**
         * @brief 설정을 수정 상태로 표시하고 지연 저장 시간을 다시 설정합니다.
         */
        void MarkDirty();

        /**
         * @brief 통계 창 표시 설정을 수정 가능한 참조로 반환합니다.
         * @return 통계 표시 여부를 보관하는 설정 값입니다.
         */
        bool& GetStatisticsVisibility();

        /**
         * @brief 저장된 설정을 읽고 초기 테마와 창·패널 상태를 준비합니다.
         */
        void InitializeSettings();

        /**
         * @brief 현재 에디터 설정을 파일에 저장합니다.
         * @return 설정 저장에 성공하면 true입니다.
         */
        bool SaveSettings();

        /**
         * @brief 설정 창의 섹션을 여는 메뉴를 그립니다.
         */
        void DrawSettingsMenu();

        /**
         * @brief 선택한 설정 섹션과 저장 상태를 창에 표시합니다.
         */
        void DrawSettings();

        /**
         * @brief 지정한 섹션으로 설정 창을 열고 포커스를 요청합니다.
         * @param[in] Section 열어 표시할 설정 섹션 인덱스입니다.
         */
        void OpenSettings(Index_t Section);

    private:
        /** @brief 위젯 목록을 초기화합니다. */
        void InitializeWidgets();
        /** @brief 동작 위젯 목록을 초기화합니다. */
        void InitializeActionWidgets();

        /** @brief 인터페이스 위젯 목록을 초기화합니다. */
        void InitializeInterfaceWidgets();
        /** @brief 입력 위젯 목록을 초기화합니다. */
        void InitializeInputWidgets();

        /** @brief 뷰포트 위젯 목록을 초기화합니다. */
        void InitializeViewportWidgets();
        /** @brief 기즈모 위젯 목록을 초기화합니다. */
        void InitializeGizmoWidgets();

        /** @brief 렌더링 위젯 목록을 초기화합니다. */
        void InitializeRenderingWidgets();
        /** @brief 패널 위젯 목록을 초기화합니다. */
        void InitializePanelWidgets();
        /** @brief 프로젝트 위젯 목록을 초기화합니다. */
        void InitializeProjectWidgets();

        /**
         * @brief 위젯을 등록합니다.
         * @param Widget 소유권을 전달할 위젯 객체입니다.
         */
        void RegisterWidget(std::unique_ptr<Editor::FEditorWidget> Widget);
        /**
         * @brief 버튼을 등록합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Handler 처리에 사용할 처리기입니다.
         */
        void RegisterButton(Core::FString Label, FAction Handler);
        /**
         * @brief 텍스트 입력을 등록합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Hint 처리에 사용할 Hint입니다.
         * @param Getter 처리에 사용할 조회함수입니다.
         * @param Setter 처리에 사용할 Setter입니다.
         * @param Capacity 처리에 사용할 Capacity입니다.
         */
        void RegisterTextInput(Core::FString Label, Core::FString Hint, FTextGetter Getter, FTextSetter Setter, Index_t Capacity);

        /**
         * @brief 슬라이더를 등록합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Minimum 범위의 하한입니다.
         * @param Maximum 범위의 상한입니다.
         * @param Getter 처리에 사용할 조회함수입니다.
         * @param Setter 처리에 사용할 Setter입니다.
         * @param Format 처리에 사용할 형식입니다.
         * @param DragSpeed 처리에 사용할 드래그 속력입니다.
         */
        void RegisterSlider(Core::FString Label, float Minimum, float Maximum, FFloatGetter Getter, FFloatSetter Setter, Core::FString Format, float DragSpeed = 0.0f);
        /**
         * @brief 슬라이더를 등록합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Minimum 범위의 하한입니다.
         * @param Maximum 범위의 상한입니다.
         * @param Getter 조회함수 단계에서 호출할 함수입니다.
         * @param Setter 설정 함수 단계에서 호출할 함수입니다.
         * @param Format 처리에 사용할 형식입니다.
         * @param DragSpeed 처리에 사용할 드래그 속력입니다.
         */
        void RegisterSlider(Core::FString Label, float Minimum, float Maximum, std::function<float()> Getter, std::function<void(float)> Setter, Core::FString Format, float DragSpeed = 0.0f);
        /**
         * @brief 검사 상자를 등록합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Getter 처리에 사용할 조회함수입니다.
         * @param Setter 처리에 사용할 Setter입니다.
         */
        void RegisterCheckBox(Core::FString Label, FBoolGetter Getter, FBoolSetter Setter);
        /**
         * @brief 검사 상자를 등록합니다.
         * @param Id 처리에 사용할 식별자입니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Getter 조회함수 단계에서 호출할 함수입니다.
         * @param Setter 설정 함수 단계에서 호출할 함수입니다.
         */
        void RegisterCheckBox(Core::FString Id, Core::FString Label, std::function<bool()> Getter, std::function<void(bool)> Setter);

        /**
         * @brief 입력 슬라이더를 등록합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Member 처리에 사용할 Member입니다.
         * @param Minimum 범위의 하한입니다.
         * @param Maximum 범위의 상한입니다.
         * @param Format 처리에 사용할 형식입니다.
         */
        void RegisterInputSlider(Core::FString Label, FInputFloat Member, float Minimum, float Maximum, Core::FString Format);
        /**
         * @brief 뷰포트 슬라이더를 등록합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Minimum 범위의 하한입니다.
         * @param Maximum 범위의 상한입니다.
         * @param Getter 처리에 사용할 조회함수입니다.
         * @param Setter 처리에 사용할 Setter입니다.
         * @param Format 처리에 사용할 형식입니다.
         * @param DragSpeed 처리에 사용할 드래그 속력입니다.
         */
        void RegisterViewportSlider(Core::FString Label, float Minimum, float Maximum, FViewportFloatGetter Getter, FViewportFloatSetter Setter, Core::FString Format, float DragSpeed);
        /**
         * @brief 기즈모 슬라이더를 등록합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Setting 처리에 사용할 Setting입니다.
         * @param Minimum 범위의 하한입니다.
         * @param Maximum 범위의 상한입니다.
         * @param Format 처리에 사용할 형식입니다.
         * @param DragSpeed 처리에 사용할 드래그 속력입니다.
         */
        void RegisterGizmoSlider(Core::FString Label, Editor::EGizmoSetting Setting, float Minimum, float Maximum, Core::FString Format, float DragSpeed = 0.0f);
        /**
         * @brief 통계 위젯을 등록합니다.
         * @param Group 처리에 사용할 Group입니다.
         */
        void RegisterStatisticsWidget(const Core::FString& Group);

        /**
         * @brief 실수 Change를 적용합니다.
         * @param Setter 설정 함수 단계에서 호출할 함수입니다.
         * @param Value 처리에 사용할 값입니다.
         */
        void ApplyFloatChange(const std::function<void(float)>& Setter, float Value);
        /**
         * @brief 불리언 Change를 적용합니다.
         * @param Setter 설정 함수 단계에서 호출할 함수입니다.
         * @param Value 값 여부를 지정합니다.
         */
        void ApplyBoolChange(const std::function<void(bool)>& Setter, bool Value);

        /** @brief 설정 Action를 저장합니다. */
        void SaveSettingsAction();
        /** @brief 초기화 설정 팝업을 엽니다. */
        void OpenResetSettingsPopup();
        /** @brief 설정을 닫습니다. */
        void CloseSettings();
        /** @brief 에디터 설정의 확인 초기화 설정 동작을 처리합니다. */
        void ConfirmResetSettings();
        /** @brief 설정 팝업을 닫습니다. */
        void CloseSettingsPopup();

        /** @brief 에디터 설정의 다시 로드 변경 사항 셰이더 목록 동작을 처리합니다. */
        void ReloadChangedShaders();
        /** @brief 그림자 아틀라스를 엽니다. */
        void OpenShadowAtlas();
        /** @brief 시작 장면을 저장합니다. */
        void SaveStartupScene();

        /**
         * @brief 테마 필터를 반환합니다.
         * @return 테마 필터입니다.
         */
        Core::FString GetThemeFilter() const;
        /**
         * @brief 테마 필터를 설정합니다.
         * @param Value 테마 필터에 적용할 새 값입니다.
         */
        void SetThemeFilter(const Core::FString& Value);
        /**
         * @brief 시작 장면을 반환합니다.
         * @return 시작 장면입니다.
         */
        Core::FString GetStartupScene() const;
        /**
         * @brief 시작 장면을 설정합니다.
         * @param Value 시작 장면에 적용할 새 값입니다.
         */
        void SetStartupScene(const Core::FString& Value);

        /**
         * @brief 자동 UI 스케일 상태인지 확인합니다.
         * @return 자동 UI 스케일 조건을 만족하면 true입니다.
         */
        bool IsAutomaticUIScale() const;
        /**
         * @brief 자동 UI 스케일을 설정합니다.
         * @param Automatic 자동 여부를 지정합니다.
         */
        void SetAutomaticUIScale(bool Automatic);
        /**
         * @brief 수동 UI 스케일 상태인지 확인합니다.
         * @return 수동 UI 스케일 조건을 만족하면 true입니다.
         */
        bool IsManualUIScale() const;
        /**
         * @brief 사용자 UI 스케일을 반환합니다.
         * @return 사용자 UI 스케일입니다.
         */
        float GetUserUIScale() const;
        /**
         * @brief 사용자 UI 스케일을 설정합니다.
         * @param Scale 처리에 사용할 스케일입니다.
         */
        void SetUserUIScale(float Scale);
        /**
         * @brief 글꼴 크기를 반환합니다.
         * @return 글꼴 크기입니다.
         */
        float GetFontSize() const;
        /**
         * @brief 글꼴 크기를 설정합니다.
         * @param Size 처리에 사용할 크기입니다.
         */
        void SetFontSize(float Size);

        /**
         * @brief 키보드 내비게이션 활성화되어 있는지 확인합니다.
         * @return 키보드 내비게이션 활성화되어 있으면 true입니다.
         */
        bool IsKeyboardNavigationEnabled() const;
        /**
         * @brief 키보드 내비게이션 활성화를 설정합니다.
         * @param Enabled 이 기능의 활성화 여부입니다.
         */
        void SetKeyboardNavigationEnabled(bool Enabled);
        /**
         * @brief 제목 막대 이동 전용 상태인지 확인합니다.
         * @return 제목 막대 이동 전용 조건을 만족하면 true입니다.
         */
        bool IsTitleBarMoveOnly() const;
        /**
         * @brief 제목 막대 이동 전용을 설정합니다.
         * @param Enabled 이 기능의 활성화 여부입니다.
         */
        void SetTitleBarMoveOnly(bool Enabled);
        /**
         * @brief 입력 실수를 반환합니다.
         * @param Member 처리에 사용할 Member입니다.
         * @return 입력 실수입니다.
         */
        float GetInputFloat(FInputFloat Member) const;
        /**
         * @brief 입력 실수를 설정합니다.
         * @param Member 처리에 사용할 Member입니다.
         * @param Value 입력 실수에 적용할 새 값입니다.
         */
        void SetInputFloat(FInputFloat Member, float Value);

        /**
         * @brief 가로 분할을 반환합니다.
         * @return 가로 분할입니다.
         */
        float GetHorizontalSplit() const;
        /**
         * @brief 가로 분할을 설정합니다.
         * @param Value 가로 분할에 적용할 새 값입니다.
         */
        void SetHorizontalSplit(float Value);
        /**
         * @brief 세로 분할을 반환합니다.
         * @return 세로 분할입니다.
         */
        float GetVerticalSplit() const;
        /**
         * @brief 세로 분할을 설정합니다.
         * @param Value 세로 분할에 적용할 새 값입니다.
         */
        void SetVerticalSplit(float Value);
        /**
         * @brief 뷰포트 실수를 반환합니다.
         * @param Getter 처리에 사용할 조회함수입니다.
         * @return 뷰포트 실수입니다.
         */
        float GetViewportFloat(FViewportFloatGetter Getter) const;
        /**
         * @brief 뷰포트 실수를 설정합니다.
         * @param Setter 처리에 사용할 Setter입니다.
         * @param Value 뷰포트 실수에 적용할 새 값입니다.
         */
        void SetViewportFloat(FViewportFloatSetter Setter, float Value);

        /**
         * @brief 필드 의 뷰를 반환합니다.
         * @return 필드 의 뷰입니다.
         */
        float GetFieldOfView() const;
        /**
         * @brief 필드 의 뷰를 설정합니다.
         * @param Value 필드 의 뷰에 적용할 새 값입니다.
         */
        void SetFieldOfView(float Value);
        /**
         * @brief 근거리 클립을 반환합니다.
         * @return 근거리 클립입니다.
         */
        float GetNearClip() const;
        /**
         * @brief 근거리 클립을 설정합니다.
         * @param Value 근거리 클립에 적용할 새 값입니다.
         */
        void SetNearClip(float Value);
        /**
         * @brief 원거리 클립을 반환합니다.
         * @return 원거리 클립입니다.
         */
        float GetFarClip() const;
        /**
         * @brief 원거리 클립을 설정합니다.
         * @param Value 원거리 클립에 적용할 새 값입니다.
         */
        void SetFarClip(float Value);

        /**
         * @brief 기즈모 실수를 반환합니다.
         * @param Setting 처리에 사용할 Setting입니다.
         * @return 기즈모 실수입니다.
         */
        float GetGizmoFloat(Editor::EGizmoSetting Setting) const;
        /**
         * @brief 기즈모 실수를 설정합니다.
         * @param Setting 처리에 사용할 Setting입니다.
         * @param Value 기즈모 실수에 적용할 새 값입니다.
         */
        void SetGizmoFloat(Editor::EGizmoSetting Setting, float Value);
        /**
         * @brief 표시 Option를 반환합니다.
         * @param Member 처리에 사용할 Member입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool GetShowOption(FShowFlag Member) const;
        /**
         * @brief 표시 Option를 설정합니다.
         * @param Member 처리에 사용할 Member입니다.
         * @param Value 값 여부를 지정합니다.
         */
        void SetShowOption(FShowFlag Member, bool Value);
        /**
         * @brief 뷰포트 명령 선택 표시 상태인지 확인합니다.
         * @param Command 처리에 사용할 명령입니다.
         * @return 뷰포트 명령 선택 표시 조건을 만족하면 true입니다.
         */
        bool IsViewportCommandChecked(Editor::EViewportCommand Command) const;
        /**
         * @brief 뷰포트 명령 Checked를 설정합니다.
         * @param Command 처리에 사용할 명령입니다.
         * @param Enabled 이 기능의 활성화 여부입니다.
         */
        void SetViewportCommandChecked(Editor::EViewportCommand Command, bool Enabled);

        /**
         * @brief 수직 동기화 활성화되어 있는지 확인합니다.
         * @return 수직 동기화 활성화되어 있으면 true입니다.
         */
        bool IsVSyncEnabled() const;
        /**
         * @brief 수직 동기화 활성화를 설정합니다.
         * @param Enabled 이 기능의 활성화 여부입니다.
         */
        void SetVSyncEnabled(bool Enabled);
        /**
         * @brief 통계 창 표시 상태인지 확인합니다.
         * @return 통계 창 표시 조건을 만족하면 true입니다.
         */
        bool IsStatisticsWindowVisible() const;
        /**
         * @brief 통계 창 표시를 설정합니다.
         * @param Visible 표시 여부를 지정합니다.
         */
        void SetStatisticsWindowVisible(bool Visible);
        /**
         * @brief 탭 표시 상태인지 확인합니다.
         * @param Id 처리에 사용할 식별자입니다.
         * @return 탭 표시 조건을 만족하면 true입니다.
         */
        bool IsTabVisible(const Core::FString& Id) const;
        /**
         * @brief 탭 표시를 설정합니다.
         * @param Id 처리에 사용할 식별자입니다.
         * @param Visible 표시 여부를 지정합니다.
         */
        void SetTabVisible(const Core::FString& Id, bool Visible);
        /**
         * @brief 통계 활성화되어 있는지 확인합니다.
         * @param Group 처리에 사용할 Group입니다.
         * @return 통계 활성화되어 있으면 true입니다.
         */
        bool IsStatisticEnabled(const Core::FString& Group) const;
        /**
         * @brief 통계 활성화를 설정합니다.
         * @param Group 처리에 사용할 Group입니다.
         * @param Enabled 이 기능의 활성화 여부입니다.
         */
        void SetStatisticEnabled(const Core::FString& Group, bool Enabled);

        /**
         * @brief 위젯을 그립니다.
         * @param Id 처리에 사용할 식별자입니다.
         */
        void DrawWidget(const char* Id);
        /**
         * @brief 설정 클라이언트를 반환합니다.
         * @return 설정 클라이언트에 대한 참조입니다.
         */
        Editor::FEditorViewportClient& GetSettingsClient() const;

        /**
         * @brief 프로젝트의 에디터 설정 파일을 읽어 현재 상태에 반영합니다.
         */
        void LoadSettings();

        /**
         * @brief 에디터 설정을 아카이브 모드에 따라 읽거나 씁니다.
         * @param[in,out] Archive 읽기·쓰기 모드를 제공하는 아카이브입니다.
         */
        void SerializeSettings(Serialization::FJsonArchive& Archive);

        /**
         * @brief 테마·글꼴·배율 등 인터페이스 설정을 표시합니다.
         */
        void DrawInterfaceSettings();

        /**
         * @brief 선택한 뷰포트의 카메라와 표시 설정을 편집합니다.
         */
        void DrawViewportSettings();

        /**
         * @brief 기즈모 크기와 이동·회전·스케일 스냅 설정을 편집합니다.
         */
        void DrawGizmoSettings();

        /**
         * @brief 렌더링과 그림자 관련 에디터 설정을 편집합니다.
         */
        void DrawRenderingSettings();

        /**
         * @brief 패널 표시와 드로어·도킹 배치 설정을 편집합니다.
         */
        void DrawPanelSettings();

        /**
         * @brief 시작 레벨 등 프로젝트 설정을 편집합니다.
         */
        void DrawProjectSettings();

        /**
         * @brief 외부 테마 파일을 선택해 테마 카탈로그로 가져옵니다.
         */
        void ImportTheme();

        /**
         * @brief 에디터 설정을 기본값으로 되돌리고 다시 적용하도록 표시합니다.
         */
        void ResetSettings();

    private:
        /** @brief 위젯 목록 항목을 키로 조회하는 매핑입니다. */
        std::unordered_map<Core::FString, std::unique_ptr<Editor::FEditorWidget>> mWidgets{};

        /**
         * @brief 편집 대상과 공유 서비스에 접근하는 에디터 컨텍스트의 비소유 주소입니다.
         */
        Editor::FEditorContext* mContext{};

        /**
         * @brief Win32 창·입력·파일 선택을 제공하는 플랫폼 애플리케이션입니다.
         */
        Platform::FWindowsApplication* mPlatform{};

        /**
         * @brief PIE의 월드·재생·입력 상태를 관리하는 공유 세션입니다.
         */
        Editor::FPlayInEditorSession* mPlaySession{};

        /**
         * @brief 뷰포트 분할·입력·최대화 배치를 관리하는 서비스입니다.
         */
        Editor::FEditorViewportLayout& mViewportLayout;

        /**
         * @brief 주 탭과 레벨 패널의 도킹 배치·포커스를 관리하는 서비스입니다.
         */
        Editor::FEditorWorkspace& mWorkspace;

        /**
         * @brief 위젯·주 탭을 등록하고 표시하는 탭 관리자입니다.
         */
        Editor::FEditorTabManager& mTabs;

        /**
         * @brief 드로어 등록 정보 또는 공유 드로어 관리 서비스입니다.
         */
        Editor::FEditorDrawerManager& mDrawers;

        /**
         * @brief 글꼴·DPI에 맞는 에디터 표시 배율 서비스입니다.
         */
        Editor::FImGuiUIScale& mUIScale;

        /**
         * @brief ImGui 창·도킹 배치를 저장할 INI 파일 경로입니다.
         */
        Core::FString mIniPath{};

        /**
         * @brief 사용 가능한 테마와 가져온 테마의 카탈로그입니다.
         */
        Editor::FImGuiThemeCatalog mThemes{};

        /**
         * @brief 에디터 설정 JSON 파일 경로입니다.
         */
        std::filesystem::path mSettingsPath{};

        /**
         * @brief 설정 읽기·저장 결과를 표시할 문자열입니다.
         */
        Core::FString mSettingsStatus{};

        /**
         * @brief 테마 목록 검색 입력 버퍼입니다.
         */
        Core::TStaticArray<char, 256> mThemeFilter{};

        /**
         * @brief 프로젝트를 열 때 로드할 시작 레벨 경로 입력 버퍼입니다.
         */
        Core::TStaticArray<char, 1024> mStartupScene{};

        /**
         * @brief 현재 선택한 테마 인덱스입니다.
         */
        Index_t mThemeIndex{};

        /**
         * @brief 뷰포트 설정에서 선택한 대상 슬롯 인덱스입니다.
         */
        Index_t mSettingsViewport{};

        /**
         * @brief 설정 창에서 선택한 섹션 인덱스입니다.
         */
        Index_t mSettingsSection{};

        /**
         * @brief 설정에서 선택한 글꼴 크기입니다.
         */
        float mFontSize{16.0f};

        /**
         * @brief 변경된 설정을 저장하기까지 남은 지연 시간입니다.
         */
        float mSettingsSaveDelay{};

        /**
         * @brief 설정 창의 표시 여부입니다.
         */
        bool mSettingsOpen{};

        /**
         * @brief 설정 창에 포커스를 요청할지 나타냅니다.
         */
        bool mFocusSettings{};

        /**
         * @brief 저장하지 않은 설정 변경이 있는지 나타냅니다.
         */
        bool mSettingsDirty{};

        /**
         * @brief 테마·글꼴·배율을 다시 적용해야 하는지 나타냅니다.
         */
        bool mAppearanceDirty{};

        /**
         * @brief 통계 창 표시 여부입니다.
         */
        bool mShowStatistics{};
    };

}
