/**
 * @file SceneSerializer.h
 * @brief 월드, 액터와 컴포넌트의 장면 파일 직렬화를 제공합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/EWorldType.h"

#include <filesystem>
#include <span>

namespace Asset {
    class FAssetManager;
}

namespace Core {
    class FArchive;
}

namespace Engine {

    class FWorldContext;

    /**
     * @brief 리플렉션 프로퍼티를 사용하여 월드와 액터·컴포넌트를 JSON으로 저장하고 복원합니다.
     * @ingroup Engine
     */
    class FSceneSerializer {
    public:
        /**
         * @brief 월드 컨텍스트를 JSON 장면 파일로 저장합니다.
         * @param[in] Path 읽거나 쓸 파일 경로입니다.
         * @param[in,out] Context 저장할 월드 컨텍스트입니다.
         * @param[in,out] Error 실패 시 원인을 기록할 문자열입니다.
         * @return 조건을 만족하거나 작업이 성공하면 true, 그렇지 않으면 false입니다.
         */
        static bool Save(const std::filesystem::path& Path, Engine::FWorldContext* Context, Core::FString& Error);

        /**
         * @brief 장면 파일을 읽고 검증한 새 월드 컨텍스트를 반환합니다.
         * @param[in] Path 읽을 장면 파일 경로입니다.
         * @param[out] Error 실패 시 원인을 기록할 문자열입니다.
         * @param[in] Assets 로드한 월드의 에셋을 조회할 관리자의 비소유 주소이며 생략할 수 있습니다.
         * @param[in] Type 새 월드의 용도입니다. 게임 실행에는 Game을, 편집에는 기본값 Editor를 사용합니다.
         * @return 생성한 월드 컨텍스트의 단독 소유권이며, 실패하면 nullptr입니다.
         */
        static std::unique_ptr<Engine::FWorldContext> Load(const std::filesystem::path& Path, Core::FString& Error, Asset::FAssetManager* Assets = nullptr, Engine::EWorldType Type = Engine::EWorldType::Editor);

        /**
         * @brief 장면 직렬화기에서 계산하거나 보관한 분할 페이로드를 반환합니다.
         * @param Payload 처리에 사용할 페이로드입니다.
         * @param Json 처리한 JSON을 기록할 인수입니다.
         * @param Navigation 처리한 내비게이션을 기록할 인수입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool SplitPayload(std::span<const Uint8> Payload, std::span<const Uint8>& Json, std::span<const Uint8>& Navigation, Core::FString& Error);
        /**
         * @brief 페이로드를 빌드합니다.
         * @param Json 처리에 사용할 JSON입니다.
         * @param Navigation 처리에 사용할 내비게이션입니다.
         * @param Payload 처리한 페이로드를 기록할 인수입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool BuildPayload(std::span<const Uint8> Json, std::span<const Uint8> Navigation, Core::TArray<Uint8>& Payload, Core::FString& Error);

        /**
         * @brief 아카이브 모드에 따라 값을 읽거나 저장합니다.
         * @param[in,out] Archive 모드에 따라 값을 읽거나 쓸 아카이브입니다.
         * @param[in,out] Context 직렬화할 월드 컨텍스트입니다.
         */
        static void Serialize(Core::FArchive& Archive, Engine::FWorldContext* Context);
    };

}
