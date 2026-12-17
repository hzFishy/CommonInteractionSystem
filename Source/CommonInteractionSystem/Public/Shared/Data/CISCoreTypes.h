// By hzFishy - 2025 - Do whatever you want with it.

#pragma once

#include "NativeGameplayTags.h"
#include "CISCoreTypes.generated.h"
class UCISFocusComponent;

	
	/*----------------------------------------------------------------------------
		Logging
	----------------------------------------------------------------------------*/
COMMONINTERACTIONSYSTEM_API DECLARE_LOG_CATEGORY_EXTERN(LogCISValidation, Log, All);

#define CIS_LOG_Validation_E(FORMAT, ...) FU_LOG_Validation_E(LogCISValidation, FORMAT, ##__VA_ARGS__);

	
	/*----------------------------------------------------------------------------
		Gameplay Tags
	----------------------------------------------------------------------------*/
COMMONINTERACTIONSYSTEM_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_CIS_Interaction_Events_AbilityActivate);
COMMONINTERACTIONSYSTEM_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_CIS_Interaction_Types_Single);
COMMONINTERACTIONSYSTEM_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_CIS_Interaction_Types_Hold);
COMMONINTERACTIONSYSTEM_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_CIS_Shared_Icons_DefaultInteraction);


	/*----------------------------------------------------------------------------
		Types
	----------------------------------------------------------------------------*/
USTRUCT(BlueprintType, DisplayName="Interaction Focus Params")
struct COMMONINTERACTIONSYSTEM_API FCISInteractionFocusParams
{
	GENERATED_BODY()

	FCISInteractionFocusParams();

	
	/////////////////////////////
	/// In
	
	/**
	 * True when we are only testing the CanFocus result.
	 * Use this to skip heavy code only meant for real focus logic
	 */
	UPROPERTY(BlueprintReadOnly, Category="CommonInteractionSystem")
	bool bIsTest;
	
	const FHitResult* FocusHitResult;
	
	/** If no override this text will be used */
	UPROPERTY(BlueprintReadOnly, Category="CommonInteractionSystem")
	FText DefaultText;
	
	/** Tags passed from Pawn Interaction Component */
	UPROPERTY(BlueprintReadOnly, Category="CommonInteractionSystem")
	FGameplayTagContainer SourceInteractionTags;

	
	/////////////////////////////
	/// Out
	
	/** If not empty we will use this instead of DefaultText */
	UPROPERTY(BlueprintReadWrite, Category="CommonInteractionSystem")
	FText OverrideText;
	
	/** Get the end focus text */
	const FText& GetFinalFocusText() const;
};

USTRUCT(BlueprintType, DisplayName="Interaction Params")
struct COMMONINTERACTIONSYSTEM_API FCISInteractionParams
{
	GENERATED_BODY()

	FCISInteractionParams();

	
	/////////////////////////////
	/// In
	
	const FHitResult* HitResult;
	
	FGameplayTag SourceInteractionTagType;
	
	/** Tags passed from Pawn Interaction Component */
	FGameplayTagContainer SourceInteractionTags;
	
	/** Tags passed from Best Focus Component */
	FGameplayTagContainer FocusTags;
	
	TWeakObjectPtr<UCISFocusComponent> ConsideredFocusComponent;
};
