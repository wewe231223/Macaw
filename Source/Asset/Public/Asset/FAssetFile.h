/**
 * @file FAssetFile.h
 * @brief 에셋 파일의 종류, 버전, 무결성 검사와 바이너리 입출력에 대한 선언입니다.
 * @ingroup Asset
 */

#pragma once

#include "Core/Types.h"
#include "Core/Guid.h"
#include "Core/ReflectionMacros.h"
#include "CoreUObject/Reflection/TNativeEnum.h"

#include <filesystem>
#include <span>
#include "FAssetFile.generated.h"

namespace Asset {

    /**
     * @brief Macaw 에셋 파일의 페이로드 종류를 구분합니다.
     */
    UENUM()
    enum class EAssetType : Uint32 {

        /**
         * @brief 액터·컴포넌트와 월드 참조를 저장하는 장면 에셋입니다.
         */
        Scene = 1,

        /**
         * @brief 정점 속성과 인덱스를 저장하는 메시 에셋입니다.
         */
        Mesh,

        /**
         * @brief 픽셀 데이터와 텍스처 설정을 저장하는 이미지 에셋입니다.
         */
        Texture,

        /**
         * @brief 셰이더·기본색과 텍스처 참조를 가진 재질 에셋입니다.
         */
        Material,

        /**
         * @brief 스킨 가중치를 포함하는 메시 에셋입니다.
         */
        SkeletalMesh,

        /**
         * @brief 시네마틱 바인딩과 트랙을 저장하는 시퀀스 에셋입니다.
         */
        Sequence,

        /**
         * @brief 공유 본 계층과 기준 포즈를 저장하는 스켈레톤 에셋입니다.
         */
        Skeleton,

        /**
         * @brief 본별 키 트랙을 저장하는 애니메이션 시퀀스 에셋입니다. 값이 파일에 기록되므로 항상 끝에 추가합니다.
         */
        AnimSequence,

        /**
         * @brief 축 설정과 샘플 시퀀스 경로를 저장하는 블렌드 스페이스 에셋입니다.
         */
        BlendSpace,

        /**
         * @brief 노드·링크·변수를 저장하는 애니메이션 그래프 에셋입니다.
         */
        AnimGraph,

        /**
         * @brief UObject Emitter와 모듈의 구성·설정을 JSON 본문으로 저장하는 파티클 시스템 에셋입니다.
         */
        ParticleSystem,
        Shader, ///< 셰이더 원본 경로와 에셋 메타데이터를 저장합니다.

        /**
         * @brief 뼈별 충돌 모양과 관절 설정을 바이너리 본문으로 저장하는 물리 에셋입니다.
         */
        PhysicsAsset,
        Redirector, ///< 옮기거나 이름을 바꾼 에셋의 새 경로를 가리킵니다.
		// 인게임 UI 위젯 트리를 JSON 본문으로 저장하는 위젯 에셋
		/** @brief 위젯 트리와 스타일을 직렬화한 UI 에셋입니다. */
		Widget,
        /** @brief 부모 머티리얼과 파라미터 재정의를 직렬화한 에셋입니다. */
        MaterialInstance
    };

    /**
     * @brief 에셋 파일의 종류, 버전, 무결성 검사와 바이너리 입출력를 담당합니다.
     */
    class FAssetFile {
    public:

        /**
         * @brief 에셋 파일 헤더를 검사하여 저장된 에셋 종류를 읽습니다.
         * @param[in] Path 헤더를 읽을 에셋 파일의 경로입니다.
         * @param[out] Type 에셋 파일에 기록하거나 검사할 종류입니다.
         * @param[out] Error 실패 원인을 받을 오류 문자열입니다.
         * @return 요청한 처리를 완료하면 true, 실패하면 false입니다.
         */
        static bool GetType(const std::filesystem::path& Path, Asset::EAssetType& Type, Core::FString& Error);

        /**
         * @brief 에셋 종류와 바이트 수를 담은 헤더 및 페이로드를 저장합니다.
         * @param[in] Path 저장할 에셋 파일의 경로입니다.
         * @param[in] Type 에셋 파일에 기록하거나 검사할 종류입니다.
         * @param[in] Payload 헤더를 제외한 에셋 본문의 바이트 데이터입니다.
         * @param[out] Error 실패 원인을 받을 오류 문자열입니다.
         * @return 요청한 처리를 완료하면 true, 실패하면 false입니다.
         * @param Guid 처리에 사용할 GUID입니다.
         */
        static bool Save(const std::filesystem::path& Path, Asset::EAssetType Type, std::span<const Uint8> Payload, Core::FString& Error, const Core::FGuid& Guid = Core::FGuid::Null());

        /**
         * @brief 식별정보를 반환합니다.
         * @param Path 작업 대상 경로입니다.
         * @param Type 처리에 사용할 타입입니다.
         * @param Guid 처리에 사용할 GUID입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool GetIdentity(const std::filesystem::path& Path, Asset::EAssetType& Type, Core::FGuid& Guid, Core::FString& Error);

        /**
         * @brief 에셋 종류와 데이터 무결성을 검사하여 페이로드를 읽습니다.
         * @param[in] Path 읽을 에셋 파일의 경로입니다.
         * @param[in] Type 에셋 파일에 기록하거나 검사할 종류입니다.
         * @param[out] Payload 헤더를 제외한 에셋 본문의 바이트 데이터입니다.
         * @param[out] Error 실패 원인을 받을 오류 문자열입니다.
         * @return 요청한 처리를 완료하면 true, 실패하면 false입니다.
         */
        static bool Load(const std::filesystem::path& Path, Asset::EAssetType Type, Core::TArray<Uint8>& Payload, Core::FString& Error);

        /**
         * @brief 에셋 파일에서 계산하거나 보관한 Migrate를 반환합니다.
         * @param Path 작업 대상 경로입니다.
         * @param Type 처리에 사용할 타입입니다.
         * @param Migrated Migrated 여부를 지정합니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool Migrate(const std::filesystem::path& Path, Asset::EAssetType& Type, bool& Migrated, Core::FString& Error);

        /**
         * @brief 최대 페이로드 크기를 반환합니다.
         * @return 최대 페이로드 크기입니다.
         */
        static Uint64 GetMaximumPayloadSize();

        /**
         * @brief 썸네일을 읽어 들입니다.
         * @param Path 작업 대상 경로입니다.
         * @param Type 처리에 사용할 타입입니다.
         * @param Thumbnail 처리한 썸네일을 기록할 인수입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool LoadThumbnail(const std::filesystem::path& Path, Asset::EAssetType Type, Core::TArray<Uint8>& Thumbnail);
        /**
         * @brief 썸네일을 저장합니다.
         * @param Path 작업 대상 경로입니다.
         * @param Type 처리에 사용할 타입입니다.
         * @param Thumbnail 처리에 사용할 썸네일입니다.
         * @param SavedTime 처리에 사용할 저장된 시간입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool SaveThumbnail(const std::filesystem::path& Path, Asset::EAssetType Type, std::span<const Uint8> Thumbnail, std::filesystem::file_time_type SavedTime, Core::FString& Error);
    };

}
