// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/ABGameMode.h"
#include "ABGameMode.h"
#include "Player/ABPlayerController.h"

#include <ArenaBattle.h>
#include "ABGameState.h"

#include <EngineUtils.h>
#include <GameFramework/PlayerStart.h>

AABGameMode::AABGameMode()
{
	static ConstructorHelpers::FClassFinder<APawn> DefaultPawnClassRef(TEXT("/Script/Engine.Blueprint'/Game/ArenaBattle/Blueprint/BP_ABCharacterPlayer.BP_ABCharacterPlayer_C'"));
	if (DefaultPawnClassRef.Class)
	{
		DefaultPawnClass = DefaultPawnClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerClassRef(TEXT("/Script/ArenaBattle.ABPlayerController"));
	if (PlayerControllerClassRef.Class)
	{
		PlayerControllerClass = PlayerControllerClassRef.Class;
	}

	GameStateClass = AABGameState::StaticClass();
}

FTransform AABGameMode::GetRandomStartTransform() const
{
	// 플레이어 스타트 액터 배열에서 랜덤으로 선택 후 반환
	if (PlayerStartArray.Num() == 0)
	{
		return FTransform(FVector(0.0f, 0.0f, 45.8f));
	}

	// 랜덤으로 인덱스 선택
	int32 RandIndex = FMath::RandRange(0, PlayerStartArray.Num() - 1);

	return PlayerStartArray[RandIndex]->GetActorTransform();
}

void AABGameMode::OnPlayerKilled(AController* Killer, AController* KilledPlayer, APawn* KilledPawn)
{

}

void AABGameMode::PreLogin(
	const FString& Options, 
	const FString& Address, 
	const FUniqueNetIdRepl& UniqueId, 
	FString& ErrorMessage)
{
	AB_LOG(LogABNetwork, Log, TEXT("%s"), TEXT("====================="));
	AB_LOG(LogABNetwork, Log, TEXT("%s"), TEXT("Begin"));

	Super::PreLogin(Options, Address, UniqueId, ErrorMessage);

	// 클라이언트의 접속 거부 처리
	// ErrorMessage값에 빈 문자열이 아닌 값을 설정하면 접속 거부 가능
	// GameModeBase.h의 PreLogin함수 선언 설명 참고
	//ErrorMessage = TEXT("Server is full.");

	//NetDriver 가져오기
	UNetDriver* NetDriver = GetNetDriver();

	// 클라커넥션인지인지 서버커넥션인지인지 구분을 왜 안함? -> 게임모드는 서버것이기때문에... 
	if (NetDriver)
	{
		// 서버 입장에서 클라의 접속이 있는지 확인
		if (NetDriver->ClientConnections.Num() == 0)
		{
			AB_LOG(LogABNetwork, Log, TEXT("%s"), TEXT("No Clinet Connections"));
		}
		else
		{
			for (const auto& Connection : NetDriver->ClientConnections)
			{
				AB_LOG(
					LogABNetwork, 
					Log, 
					TEXT("Clinet Connection: %s"),
					*Connection->GetName());

			}
		}
	}
	else
	{
		AB_LOG(LogABNetwork, Log, TEXT("%s"), TEXT("No NetDriver"));
	}

	AB_LOG(LogABNetwork, Log, TEXT("%s"), TEXT("End"));

}

APlayerController* AABGameMode::Login(
	UPlayer* NewPlayer, 
	ENetRole InRemoteRole, 
	const FString& Portal, 
	const FString& Options, 
	const FUniqueNetIdRepl& UniqueId, 
	FString& ErrorMessage)
{
	AB_LOG(LogABNetwork, Log, TEXT("%s"), TEXT("Begin"));

	APlayerController* NewPlayerController 
		= Super::Login(NewPlayer, InRemoteRole, Portal, Options, UniqueId, ErrorMessage);

	AB_LOG(LogABNetwork, Log, TEXT("%s"), TEXT("End"));

	return NewPlayerController;
}

void AABGameMode::PostLogin(APlayerController* NewPlayer)
{
	//AB_LOG(LogABNetwork, Log, TEXT("%s"), TEXT("Begin"));
	Super::PostLogin(NewPlayer);
	//AB_LOG(LogABNetwork, Log, TEXT("%s"), TEXT("End"));

}

void AABGameMode::StartPlay()
{
	//AB_LOG(LogABNetwork, Log, TEXT("%s"), TEXT("Begin"));
	Super::StartPlay();
	//AB_LOG(LogABNetwork, Log, TEXT("%s"), TEXT("End"));

	// 월드에 배치된 플레이어 스타트 액터 검색 후 저장
	// EngineUtils.h 인클루드 필요
	for (auto* PlayerStart : TActorRange<APlayerStart>(GetWorld()))
	{
		PlayerStartArray.Add(PlayerStart);
	}


}
