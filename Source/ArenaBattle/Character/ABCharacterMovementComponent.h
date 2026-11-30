// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ABCharacterMovementComponent.generated.h"

class ABFNetworkPredictionData_Client_Character 
	: public FNetworkPredictionData_Client_Character
{
	// 편의 목적으로 부모를 가리키는 키워드 재정의
	using Super = FNetworkPredictionData_Client_Character;

public:
	ABFNetworkPredictionData_Client_Character(
		const UCharacterMovementComponent& ClientMovement);

	virtual FSavedMovePtr AllocateNewMove() override;

};
class FABSavedMove_Character : public FSavedMove_Character
{
	using Super = FSavedMove_Character;
public:
	// 재사용을 위해 속성 초기화할 때 사용
	virtual void Clear() override;

	// 위치 설정
	virtual void SetInitialPosition(ACharacter* Character) override;

	// 특정 움직임에 커스텀 플래그 지정. 
	virtual uint8 GetCompressedFlags() const override;

	// 필요한 속성 추가
	// 텔레포트 입력이 눌렸는지 확인하는 플래그.  
	// 입력이 전달되면 true로 설정. 
	uint8 bPressedTeleport : 1;

	// 텔레포트가 수행 중인지 확인하는 플래그. 
	uint8 bDidTeleport : 1;

};
/**
 * 
 */
UCLASS()
class ARENABATTLE_API UABCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()
public:
	UABCharacterMovementComponent();

	// 텔레포트 입력 전달 받을 때 사용할 함수
	void SetTeleportCommand();

protected:
	// 텔레포트 처리 함수
	virtual void ABTeleport();
	// OnMovementUpdated() override : PerformMovement에 텔포 이동 구현.
	virtual void OnMovementUpdated(
		float DeltaSeconds, 
		const FVector& OldLocation, 
		const FVector& OldVelocity) override;
	virtual class FNetworkPredictionData_Client* GetPredictionData_Client() 
		const override;
	virtual void UpdateFromCompressedFlags(uint8 Flags) override;
public:
	// 텔레포트 입력이 눌렸는지 확인하는 플래그.  
	// 입력이 전달되면 true로 설정. 
	uint8 bPressedTeleport : 1;

	// 텔레포트가 수행 중인지 확인하는 플래그. 
	uint8 bDidTeleport : 1;

protected:
	// 텔레포트 거리
	UPROPERTY()
	float TeleportOffset;

	UPROPERTY()
	float TeleportCooltime;

};
