// Copyright Night


#include "Player/AuraPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Interaction/EnemyInterface.h"

AAuraPlayerController::AAuraPlayerController()
{
	// 开启网络复制，使服务器能够与所属客户端同步玩家控制器
	bReplicates = true;
}

void AAuraPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	CursorTrace();
}

void AAuraPlayerController::CursorTrace()
{
	FHitResult CursorHit;
	GetHitResultUnderCursor(ECC_Visibility, false, CursorHit);
	if (!CursorHit.bBlockingHit) return;

	LastActor = ThisActor;
	ThisActor = Cast<IEnemyInterface>(CursorHit.GetActor());
	
	/**
	*	鼠标线追踪，下面是可能出现的场景：
	*	A.LastActor为空，ThisActor也为空
	*		- 什么都不做
	*	B.LastActor为空，ThisActor非空
	*		- 高光这个Actor
	*	C.LastActor非空，ThisActor为空
	*		- 取消高光LastActor
	*	D.LastActor非空，ThisActor非空，但是LastActor和ThisActor不一样
	*		- 取消高光LastActor
	*		- 高光ThisActor
	*	E.LastActor非空，ThisActor非空，并且LastActor和ThisActor一样
	*		- 什么都不做
	*/

	if (LastActor == nullptr)
	{
		if (ThisActor !=nullptr)
		{
			// B情况
			ThisActor->HighlightActor();
		}
		else
		{
			// A情况 - 什么都不做
		}
	}
	else // LastActor非空
	{
		if (ThisActor == nullptr)
		{
			// C情况
			LastActor->UnHighlightActor();
		}
		else // 都非空
		{
			if (LastActor != ThisActor)
			{
				// D情况
				LastActor->UnHighlightActor();
				ThisActor->HighlightActor();
			}
			else
			{
				// E情况 - 什么都不做
			}
		}
	}

}

void AAuraPlayerController::BeginPlay()
{
	Super::BeginPlay();
	check(AuraContext);

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	check(Subsystem);
	Subsystem->AddMappingContext(AuraContext, 0);

	// 显示鼠标光标，并设置默认光标样式
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;

	// 设置游戏与 UI 共存的输入模式，UI 优先处理输入，未处理的输入交给游戏
	FInputModeGameAndUI InputModeData;

	// 不将鼠标锁定在游戏视口内
	InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	// 按下鼠标按键临时捕获鼠标时，保持光标可见
	InputModeData.SetHideCursorDuringCapture(false);
	// 将输入模式应用到当前玩家控制器
	SetInputMode(InputModeData);
}

void AAuraPlayerController::SetupInputComponent()
{
	// 调用父类函数，完成输入组件的基础初始化
	Super::SetupInputComponent();

	// 将输入组件转换为增强输入组件，转换失败时在开发环境中触发断言
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);

	// 绑定移动输入动作，满足触发条件时调用当前控制器的 Move 函数
	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAuraPlayerController::Move);
}

void AAuraPlayerController::Move(const FInputActionValue& InputActionValue)
{
	// 获取增强输入系统传入的二维移动向量（X 控制左右，Y 控制前后）
	const FVector2D InputAxisVector = InputActionValue.Get<FVector2D>();
	// 获取当前控制器的控制旋转
	const FRotator Rotation = GetControlRotation();
	// 仅保留偏航角，用于计算水平面上的移动方向
	const FRotator YawRotation(0, Rotation.Yaw, 0);
	// 根据控制器的水平旋转构造旋转矩阵，获取世界空间中的前方和右方单位向量
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		ControlledPawn->AddMovementInput(ForwardDirection, InputAxisVector.Y);
		ControlledPawn->AddMovementInput(RightDirection, InputAxisVector.X);
	}
}