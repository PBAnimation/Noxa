#pragma once

#include "CoreMinimal.h"
#include "InteracInterface.generated.h"

UINTERFACE(BlueprintType)
class NOXA_API UInteractInterface : public UInterface
{
	
	GENERATED_BODY()
	
};

class NOXA_API IInteractInterface
{
	GENERATED_BODY()
	
public:
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void Interact(AActor* InteractingActor);
};
