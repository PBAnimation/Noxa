#pragma once

#include "UObject/Interface.h"
#include "OnAttackUpgradeInterface.generated.h"

UINTERFACE()
class NOXA_API UOnAttackUpgradeInterface : public UInterface
{
	GENERATED_BODY()
	
};

class NOXA_API IOnAttackUpgradeInterface
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void OnAttack();
};