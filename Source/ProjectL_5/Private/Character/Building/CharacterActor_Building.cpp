#include "Character/Building/CharacterActor_Building.h"

UCharacterActor_Building::UCharacterActor_Building()
{
}

void UCharacterActor_Building::BeginPlay()
{
	Super::BeginPlay();

	character->GetCharacterMovement()->DisableMovement();

	OnSpawnHandler();
}

