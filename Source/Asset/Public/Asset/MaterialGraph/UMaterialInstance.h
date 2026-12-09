/**
 * @file
 * @brief 부모 머티리얼에 대한 참조와 인스턴스별 파라미터 재정의를 관리합니다.
 * @ingroup Asset
 */

#pragma once

#include "Asset/UMaterial.h"
#include "Core/GuidHash.h"
#include "UMaterialInstance.generated.h"

namespace Asset {
    /** @brief 부모 그래프 파라미터를 인스턴스에서 대체할 값 또는 텍스처입니다. */
    struct FMaterialParameterOverride {
        /** @brief 식별자입니다. */
        Core::FGuid mId{Core::FGuid::Null()};
        /** @brief 머티리얼 파라미터 재정의에 사용하는 타입입니다. */
        Asset::EMaterialExpression mType{};
        /** @brief 머티리얼 파라미터 재정의에 사용하는 값입니다. */
        FVector4 mValue{};
        /** @brief 머티리얼 파라미터 재정의에 사용하는 텍스처입니다. */
        Core::FGuid mTexture{Core::FGuid::Null()};

        /**
         * @brief 머티리얼 파라미터 재정의의 값을 피연산자와 비교합니다.
         * @param Other 연산에 사용할 피연산자입니다.
         * @return 두 값의 비교 결과입니다.
         */
        bool operator==(const Asset::FMaterialParameterOverride& Other) const = default;
    };

    /** @brief 부모 머티리얼에 대한 참조와 인스턴스별 파라미터 재정의를 관리합니다. */
    UCLASS()
    class UMaterialInstance final : public Asset::UMaterial {
        GENERATED_BODY()

    public:
        /** @brief 머티리얼 인스턴스를 기본 초기 상태로 구성합니다. */
        UMaterialInstance() = default;
        /** @brief 머티리얼 인스턴스의 수명을 종료합니다. */
        ~UMaterialInstance() override = default;

    public:
        /**
         * @brief 부모를 반환합니다.
         * @return 부모의 주소입니다.
         */
        Asset::UMaterial* GetParent() const;
        /**
         * @brief 부모를 설정합니다.
         * @param Parent 처리에 사용할 부모입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetParent(Asset::UMaterial& Parent, Core::FString& Error);

        /**
         * @brief 재정의목록을 반환합니다.
         * @return 재정의목록에 대한 읽기 전용 참조입니다.
         */
        const Core::TArray<Asset::FMaterialParameterOverride>& GetOverrides() const;
        /**
         * @brief 재정의목록을 설정합니다.
         * @param Overrides 처리에 사용할 재정의목록입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @param Assets 처리에 사용할 에셋 목록입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetOverrides(Core::TArray<Asset::FMaterialParameterOverride> Overrides, Core::FString& Error, Asset::FAssetManager* Assets = nullptr);

        /**
         * @brief 미리 보기 메시 GUID를 반환합니다.
         * @return 미리 보기 메시 GUID에 대한 읽기 전용 참조입니다.
         */
        const Core::FGuid& GetPreviewMeshGuid() const;
        /**
         * @brief 미리 보기 메시 GUID를 설정합니다.
         * @param Guid 처리에 사용할 GUID입니다.
         */
        void SetPreviewMeshGuid(const Core::FGuid& Guid);

    private:
        /**
         * @brief 그래프 소스를 반환합니다.
         * @return 그래프 소스의 주소입니다.
         */
        const Asset::UMaterial* GetGraphSource() const override;
        /**
         * @brief 그래프 재정의목록 리비전을 반환합니다.
         * @return 그래프 재정의목록 리비전입니다.
         */
        Core::FRevision GetGraphOverridesRevision() const override;
        /**
         * @brief 그래프 파라미터 재정의목록을 적용합니다.
         * @param Program 처리에 사용할 프로그램입니다.
         * @param Values 처리에 사용할 값 목록입니다.
         */
        void ApplyGraphParameterOverrides(const Asset::FMaterialGraphProgram& Program, std::span<FVector4> Values) const override;
        /**
         * @brief 그래프 텍스처 재정의를 반환합니다.
         * @param ParameterId 처리에 사용할 파라미터 식별자입니다.
         * @return 그래프 텍스처 재정의의 주소입니다.
         */
        Asset::UTexture2D* GetGraphTextureOverride(const Core::FGuid& ParameterId) const override;

    private:
        /** @brief 부모 객체를 가리키는 비소유 참조입니다. */
        CoreUObject::TObjectRef<Asset::UMaterial> mParent{};
        /** @brief 머티리얼 인스턴스에서 사용하는 재정의목록입니다. */
        Core::TArray<Asset::FMaterialParameterOverride> mOverrides{};
        /** @brief 텍스처 재정의목록 항목을 키로 조회하는 매핑입니다. */
        Core::TMap<Core::FGuid, CoreUObject::TObjectRef<Asset::UTexture2D>, Core::FGuidHash> mTextureOverrides{};
        /** @brief 재정의목록 리비전입니다. */
        Core::FRevision mOverridesRevision{};
        /** @brief 미리 보기 메시 GUID입니다. */
        Core::FGuid mPreviewMeshGuid{Core::FGuid::Null()};
    };
}
