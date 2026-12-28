#pragma once

#include "UObject/Interface.h"
#include "OnHitUpgradeInterface.generated.h"

UINTERFACE(BlueprintType ,Blueprintable)
class NOXA_API UOnHitUpgradeInterface : public UInterface
{
	GENERATED_BODY()
	
};

class NOXA_API IOnHitUpgradeInterface
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void OnHit(AActor* HitActor);
};
