// Fill out your copyright notice in the Description page of Project Settings.


#include "ABCharacterMovementComponent.h"
#include <ArenaBattle.h>
#include <GameFramework/Character.h>

UABCharacterMovementComponent::UABCharacterMovementComponent()
{
	// 기본값 설정. 
	bPressedTeleport = false;
	bDidTeleport = false;

	// 텔레포트로 이동할 거리(6미터)
	TeleportOffset = 600.0f;

	// 텔레포트 쿨타임(단위: 초)
	TeleportCooltime = 3.0f;
}

void UABCharacterMovementComponent::SetTeleportCommand()
{
	// 텔레포트 입력이 들어오면 변수 값을 true로 설정
	bPressedTeleport = true;

}

void UABCharacterMovementComponent::ABTeleport()
{
	// 시선 방향으로 텔레포트 이동 처리. 
	if (CharacterOwner)
	{
		AB_SUBLOG(LogABTeleport, Log, TEXT("%s"), TEXT("Teleport Begin"));

		// 텔레포트 위치 구하기
		FVector TargetLocation = CharacterOwner->GetActorLocation() +
			CharacterOwner->GetActorForwardVector() * TeleportOffset;

		// 텔레포트 수행
		CharacterOwner->TeleportTo(
			TargetLocation,
			CharacterOwner->GetActorRotation(),
			false,		// true면 테스트로 이동해보는거
			true		// 장애물 체크
		);

		// 텔레포트 수행 후 불리언 값 설정. 
		bDidTeleport = true;

		// 텔포 쿨타임 처리 타이머
		FTimerHandle Handle;
		GetWorld()->GetTimerManager().SetTimer(
			Handle,
			FTimerDelegate::CreateLambda([&]()
				{
					// 쿨타임 지낫으면 false로 변경
					bDidTeleport = false;

					AB_SUBLOG(LogABTeleport, Log, TEXT("%s"), TEXT("Teleport End"));
				}
			),TeleportCooltime, false
		);
	}
}

void UABCharacterMovementComponent::OnMovementUpdated(float DeltaSeconds, const FVector& OldLocation, const FVector& OldVelocity)
{
	Super::OnMovementUpdated(DeltaSeconds, OldLocation, OldVelocity);

	// 텔포 실행 조건 확인 후 텔포 함수 호출. 
	if (bPressedTeleport && !bDidTeleport)
	{
		ABTeleport();
	}

	if (bPressedTeleport)
	{
		bPressedTeleport = false;
	}
}

FNetworkPredictionData_Client* UABCharacterMovementComponent::GetPredictionData_Client() const
{
	if (ClientPredictionData == nullptr)
	{
		UABCharacterMovementComponent* MutableThis = const_cast<UABCharacterMovementComponent*>(this);
		MutableThis->ClientPredictionData = new ABFNetworkPredictionData_Client_Character(*this);
	}

	return ClientPredictionData;
}

void UABCharacterMovementComponent::UpdateFromCompressedFlags(uint8 Flags)
{
	Super::UpdateFromCompressedFlags(Flags);

	// 클라이언트가 압축(인코딩)해서 보낸 플래그를 복원
	bPressedTeleport = (Flags & FSavedMove_Character::FLAG_Custom_0) != 0;
	bDidTeleport = (Flags & FSavedMove_Character::FLAG_Custom_1) != 0;

	// 두 조건을 확인해서 텔포 기능 수행
	if (CharacterOwner && CharacterOwner->GetLocalRole() == ROLE_Authority)
	{
		// 텔포 입력 눌렸는데 텔포중이 아닌 경우, 텔포처리. 
		if (bPressedTeleport && !bDidTeleport)
		{
			// 서버에서 로그 출력
			AB_SUBLOG(LogABTeleport, Log, TEXT("%s"), TEXT("Teleport Begin"));

			// 텔레포트 실행
			ABTeleport();
		}
	}
}

ABFNetworkPredictionData_Client_Character::ABFNetworkPredictionData_Client_Character(
	const UCharacterMovementComponent& ClientMovement) : Super(ClientMovement)
{
}

FSavedMovePtr ABFNetworkPredictionData_Client_Character::AllocateNewMove()
{
	return FSavedMovePtr(new FABSavedMove_Character);
}

void FABSavedMove_Character::Clear()
{
	Super::Clear();

	bPressedTeleport = false;
	bDidTeleport = false;
}

void FABSavedMove_Character::SetInitialPosition(ACharacter* Character)
{
	Super::SetInitialPosition(Character);

	UABCharacterMovementComponent* ABMovement
		= Cast<UABCharacterMovementComponent>(Character->GetCharacterMovement());

	if (ABMovement)
	{
		bPressedTeleport = ABMovement->bPressedTeleport;
		bDidTeleport = ABMovement->bDidTeleport;
	}
}

uint8 FABSavedMove_Character::GetCompressedFlags() const
{
	uint8 Result = Super::GetCompressedFlags();
	/* 
	enum CompressedFlags	바이트1나로 현재 상황을 다 처리한다 네트워크 전송량도줄이고좋다
{
	FLAG_JumpPressed	= 0x01,	// Jump pressed
	FLAG_WantsToCrouch	= 0x02,	// Wants to crouch
	FLAG_Reserved_1		= 0x04,	// Reserved for future use
	FLAG_Reserved_2		= 0x08,	// Reserved for future use
	// Remaining bit masks are available for custom flags.
	FLAG_Custom_0		= 0x10,
	FLAG_Custom_1		= 0x20,
	FLAG_Custom_2		= 0x40,
	FLAG_Custom_3		= 0x80,
};
	*/
	if (bPressedTeleport)
	{
		Result |= FLAG_Custom_0;
	}
	if (bDidTeleport)
	{
		Result |= FLAG_Custom_1;
	}
	
	return Result;
}
