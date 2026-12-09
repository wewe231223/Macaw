/**
 * @file FMaterialFile.h
 * @brief 재질 에셋의 검증, 로드와 안전한 저장을 선언합니다.
 * @ingroup Asset
 */

#pragma once

#include "Core/Types.h"
#include "Core/Guid.h"
#include "Core/ReflectionMacros.h"

#include <filesystem>

namespace Serialization {
    class FMemoryArchive;
}

namespace Asset {

    class FAssetManager;
    class UMaterial;
    class UMaterialInstance;
    struct FMaterialParameterOverride;

    /**
     * @brief 프로젝트 상대 참조를 검증하며 재질 에셋을 읽고 기록합니다.
     */
    class FMaterialFile {
    public:
        /**
         * @brief 단일 머티리얼 설정과 텍스처 참조를 읽고 검증합니다.
         * @param[in] Path 재질 에셋 파일 경로입니다.
         * @param[in,out] Assets 참조를 검증하고 텍스처를 로드할 관리자입니다.
         * @param[in,out] Material 읽은 설정을 적용할 대상입니다.
         * @param[out] Error 실패 원인입니다.
         * @return 모든 설정과 텍스처를 읽으면 true입니다.
         */
        static bool Load(const std::filesystem::path& Path, Asset::FAssetManager& Assets, Asset::UMaterial& Material, Core::FString& Error);

        /**
         * @brief 설정을 기록한 임시 파일로 기존 재질 에셋 파일을 교체합니다.
         * @param[in] Path 저장할 재질 에셋 파일 경로입니다.
         * @param[in] Assets 프로젝트 경로를 검증할 관리자입니다.
         * @param[in] Material 저장할 설정입니다.
         * @param[out] Error 실패 원인입니다.
         * @return 검증과 파일 교체에 성공하면 true입니다.
         */
        static bool Save(const std::filesystem::path& Path, const Asset::FAssetManager& Assets, const Asset::UMaterial& Material, Core::FString& Error);

        /**
         * @brief 인스턴스를 읽어 들입니다.
         * @param Path 작업 대상 경로입니다.
         * @param Assets 처리에 사용할 에셋 목록입니다.
         * @param Instance 처리에 사용할 인스턴스입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool LoadInstance(const std::filesystem::path& Path, Asset::FAssetManager& Assets, Asset::UMaterialInstance& Instance, Core::FString& Error);
        /**
         * @brief 인스턴스를 저장합니다.
         * @param Path 작업 대상 경로입니다.
         * @param Instance 처리에 사용할 인스턴스입니다.
         * @param Guid 처리에 사용할 GUID입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool SaveInstance(const std::filesystem::path& Path, const Asset::UMaterialInstance& Instance, const Core::FGuid& Guid, Core::FString& Error);
        /**
         * @brief 인스턴스를 아카이브에 기록하거나 복원합니다.
         * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
         * @param Parent 처리에 사용할 부모입니다.
         * @param Overrides 처리에 사용할 재정의목록입니다.
         * @param PreviewMesh 처리에 사용할 미리 보기 메시입니다.
         */
        static void SerializeInstance(Serialization::FMemoryArchive& Archive, Core::FGuid& Parent, Core::TArray<Asset::FMaterialParameterOverride>& Overrides, Core::FGuid& PreviewMesh);
    };

}
