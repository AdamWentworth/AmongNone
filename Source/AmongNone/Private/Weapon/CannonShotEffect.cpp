#include "Weapon/CannonShotEffect.h"

#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	const FName TintParameter(TEXT("Tint"));
	const FName BrightnessParameter(TEXT("Brightness"));
	constexpr float MuzzleLifetime = 0.11f;
	constexpr float StreakLifetime = 0.095f;
	constexpr float ImpactLifetime = 0.13f;

	UMaterialInstanceDynamic* CreateGlow(UStaticMeshComponent* Mesh, const FLinearColor& Tint)
	{
		UMaterialInstanceDynamic* Material = Mesh->CreateDynamicMaterialInstance(0);
		if (Material)
		{
			Material->SetVectorParameterValue(TintParameter, Tint);
		}
		return Material;
	}

	void SetBrightness(UMaterialInstanceDynamic* Material, float Brightness)
	{
		if (Material)
		{
			Material->SetScalarParameterValue(BrightnessParameter, Brightness);
		}
	}
}

ACannonShotEffect::ACannonShotEffect()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	InitialLifeSpan = 0.28f;
	SetActorEnableCollision(false);
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("ShotOrigin")));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Glow(TEXT("/Game/Player/Weapon/Effects/M_CannonEnergy.M_CannonEnergy"));
	MuzzleFlash = CreateGlowMesh(TEXT("MuzzleFlash"), Sphere.Object, Glow.Object);
	BoltCore = CreateGlowMesh(TEXT("BoltCore"), Sphere.Object, Glow.Object);
	BoltHalo = CreateGlowMesh(TEXT("BoltHalo"), Sphere.Object, Glow.Object);
	ImpactFlash = CreateGlowMesh(TEXT("ImpactFlash"), Sphere.Object, Glow.Object);
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(SparkDirections); ++Index)
	{
		const FName Name(*FString::Printf(TEXT("ImpactSpark%d"), Index));
		ImpactSparks.Add(CreateGlowMesh(Name, Sphere.Object, Glow.Object));
	}

	MuzzleLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("MuzzleLight"));
	MuzzleLight->SetupAttachment(GetRootComponent());
	MuzzleLight->SetCastShadows(false);
	MuzzleLight->SetLightColor(FLinearColor(0.19f, 0.72f, 1.0f));
	MuzzleLight->SetAttenuationRadius(145.0f);
	MuzzleLight->SetIntensity(0.0f);
}

UStaticMeshComponent* ACannonShotEffect::CreateGlowMesh(FName Name, UStaticMesh* Mesh, UMaterialInterface* Material)
{
	UStaticMeshComponent* Component = CreateDefaultSubobject<UStaticMeshComponent>(Name);
	Component->SetupAttachment(GetRootComponent());
	Component->SetStaticMesh(Mesh);
	Component->SetMaterial(0, Material);
	Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Component->SetGenerateOverlapEvents(false);
	Component->SetCanEverAffectNavigation(false);
	Component->SetCastShadow(false);
	Component->SetVisibility(false);
	return Component;
}

void ACannonShotEffect::PlayShot(const FVector& EndPoint, const FVector& SurfaceNormal)
{
	const FVector Shot = EndPoint - GetActorLocation();
	Distance = Shot.Size();
	if (Distance > UE_SMALL_NUMBER)
	{
		SetActorRotation(Shot.Rotation());
	}
	TravelTime = FMath::Clamp(Distance / 90000.0, 0.025, 0.065);
	ImpactNormal = SurfaceNormal;

	MuzzleGlow = CreateGlow(MuzzleFlash, FLinearColor(0.43f, 0.86f, 1.0f));
	CoreGlow = CreateGlow(BoltCore, FLinearColor(0.65f, 0.94f, 1.0f));
	HaloGlow = CreateGlow(BoltHalo, FLinearColor(0.02f, 0.51f, 1.0f));
	if (!ImpactNormal.IsNearlyZero())
	{
		ImpactGlow = CreateGlow(ImpactFlash, FLinearColor(0.42f, 0.89f, 1.0f));
		SparkGlow = CreateGlow(ImpactSparks[0], FLinearColor(1.0f, 0.63f, 0.16f));
		const FMatrix Surface = FRotationMatrix::MakeFromZ(ImpactNormal);
		for (int32 Index = 0; Index < ImpactSparks.Num(); ++Index)
		{
			const float Angle = Index * HALF_PI + 0.35f;
			const FVector Tangent = Surface.GetUnitAxis(EAxis::X) * FMath::Cos(Angle)
				+ Surface.GetUnitAxis(EAxis::Y) * FMath::Sin(Angle);
			SparkDirections[Index] = (ImpactNormal * 0.7 + Tangent).GetSafeNormal();
			ImpactSparks[Index]->SetMaterial(0, SparkGlow);
		}
	}

	SetLifeSpan(TravelTime + ImpactLifetime);
	UpdateEffects();
	SetActorTickEnabled(true);
}

void ACannonShotEffect::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Age += DeltaSeconds;
	UpdateEffects();
}

void ACannonShotEffect::UpdateEffects()
{
	const float FlashFade = FMath::Max(0.0f, 1.0f - Age / MuzzleLifetime);
	MuzzleFlash->SetVisibility(FlashFade > 0.0f);
	MuzzleFlash->SetRelativeLocation(FVector(20.0, 0.0, 0.0));
	MuzzleFlash->SetRelativeScale3D(FVector(0.46, 0.23, 0.23) * (1.20 - 0.20 * FlashFade));
	SetBrightness(MuzzleGlow, 15.0f * FMath::Square(FlashFade));
	MuzzleLight->SetIntensity(260.0f * FMath::Square(FlashFade));

	const float StreakFade = FMath::Max(0.0f, 1.0f - Age / StreakLifetime);
	const double Tail = Distance * FMath::Square(1.0 - StreakFade);
	const bool bShowBolt = Distance - Tail > 1.0;
	BoltCore->SetVisibility(bShowBolt);
	BoltHalo->SetVisibility(bShowBolt);
	if (bShowBolt)
	{
		const FVector Center((Distance + Tail) * 0.5, 0.0, 0.0);
		const double Length = (Distance - Tail) * 0.01;
		BoltCore->SetRelativeLocation(Center);
		BoltHalo->SetRelativeLocation(Center);
		BoltCore->SetRelativeScale3D(FVector(Length, 0.036, 0.036));
		BoltHalo->SetRelativeScale3D(FVector(Length, 0.10, 0.10));
		SetBrightness(CoreGlow, 8.0f * StreakFade);
		SetBrightness(HaloGlow, 2.1f * StreakFade);
	}

	const float ImpactAge = Age - TravelTime;
	if (ImpactNormal.IsNearlyZero() || ImpactAge < 0.0f)
	{
		return;
	}

	const float ImpactFade = FMath::Clamp(1.0f - ImpactAge / ImpactLifetime, 0.0f, 1.0f);
	const FVector SurfacePoint = GetActorLocation() + GetActorForwardVector() * Distance + ImpactNormal * 2.0;
	ImpactFlash->SetVisibility(ImpactFade > 0.0f);
	ImpactFlash->SetWorldLocation(SurfacePoint);
	ImpactFlash->SetWorldScale3D(FVector(0.18 + ImpactAge));
	SetBrightness(ImpactGlow, 13.0f * FMath::Square(ImpactFade));
	SetBrightness(SparkGlow, 9.0f * ImpactFade);
	for (int32 Index = 0; Index < ImpactSparks.Num(); ++Index)
	{
		UStaticMeshComponent* Spark = ImpactSparks[Index];
		const FVector& Direction = SparkDirections[Index];
		Spark->SetVisibility(ImpactFade > 0.0f);
		Spark->SetWorldLocationAndRotation(SurfacePoint + Direction * (6.0 + 200.0 * ImpactAge), Direction.Rotation());
		Spark->SetWorldScale3D(FVector(0.093 * ImpactFade, 0.022, 0.022));
	}
}
