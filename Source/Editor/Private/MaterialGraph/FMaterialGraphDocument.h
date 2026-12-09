/**
 * @file
 * @brief 머티리얼 노드 편집기의 작업 상태와 그래프 연결을 관리합니다.
 * @ingroup Editor
 */

#pragma once

#include "Asset/MaterialGraph/FMaterialGraph.h"
#include "TGL/Graph.h"

namespace Editor {
    /** @brief 머티리얼 노드 편집기의 작업 상태와 그래프 연결을 관리합니다. */
    class FMaterialGraphDocument final : public TGL::FGraphSnapshot, public TGL::FGraphSchema {
    public:
        /**
         * @brief 전달받은 그래프 정보로 머티리얼 그래프 문서를 초기화합니다.
         * @param Graph 처리에 사용할 그래프입니다.
         */
        explicit FMaterialGraphDocument(const Asset::FMaterialGraph& Graph);

    public:
        /**
         * @brief 그래프를 반환합니다.
         * @return 그래프에 대한 읽기 전용 참조입니다.
         */
        const Asset::FMaterialGraph& GetGraph() const;
        /**
         * @brief 진단을 설정합니다.
         * @param Expression 처리에 사용할 표현식입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         */
        void SetDiagnostic(Uint32 Expression, const Core::FString& Error);
        std::vector<TGL::FDiagnostic> ValidateDocument(const TGL::FGraphView& View) const override;

    private:
        /**
         * @brief 노드 Actions를 수집합니다.
         * @param View 처리에 사용할 뷰입니다.
         * @param From 처리에 사용할 시작입니다.
         * @param FromPin 처리에 사용할 시작 핀입니다.
         * @return 수집 노드 Actions입니다.
         */
        std::vector<TGL::FNodeAction> CollectNodeActions(const TGL::FGraphView& View, const std::optional<TGL::FEndpoint>& From, const TGL::FPinView* FromPin) const override;
        bool ArePinTypesCompatible(const TGL::FPinView& Output, const TGL::FPinView& Input) const override;
        TGL::FConnectionResult CheckConnectionRules(const TGL::FGraphView& View, const TGL::FConnect& Connection) const override;
        TGL::FEditResult ApplyEdit(const TGL::FCreateNode& Edit) override;
        TGL::FEditResult ApplyEdit(const TGL::FConnect& Edit) override;
        TGL::FEditResult ApplyEdit(const TGL::FMoveNodes& Edit) override;
        TGL::FEditResult ApplyEdit(const TGL::FDeleteSelection& Edit) override;
        TGL::FEditResult ApplyEdit(const TGL::FSetProperty& Edit) override;
        TGL::FEditResult ApplyEdit(const TGL::FDisconnectInputs& Edit) override;
        void Refresh() override;

    private:
        /** @brief 머티리얼 그래프 문서에 사용하는 그래프입니다. */
        Asset::FMaterialGraph mGraph{};
        /** @brief 머티리얼 그래프 문서에 사용하는 진단입니다. */
        std::optional<TGL::FDiagnostic> mDiagnostic{};
        /** @brief 다음 식별자입니다. */
        Uint32 mNextId{1};
    };
}
