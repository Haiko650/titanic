#pragma once
#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "ShipBakeCommandlet.generated.h"

UCLASS()
class SHIPBAKER_API UShipBakeCommandlet final : public UCommandlet
{
    GENERATED_BODY()
public:
    UShipBakeCommandlet();
    virtual int32 Main(const FString& Params) override;
};
