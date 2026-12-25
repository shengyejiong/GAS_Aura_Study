// Copyright Night


#include "Character/AuraCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

AAuraCharacter::AAuraCharacter()
{
    // 使角色朝向移动加速度方向旋转
    GetCharacterMovement()->bOrientRotationToMovement = true;

    // 设置角色旋转速率，偏航轴每秒旋转 400 度
    GetCharacterMovement()->RotationRate = FRotator(0.f, 400.f, 0.f);

    // 启用平面移动约束
    GetCharacterMovement()->bConstrainToPlane = true;

    // 游戏开始时将角色位置投影到约束平面上
    GetCharacterMovement()->bSnapToPlaneAtStart = true;

    // 禁止角色直接跟随控制器的旋转，由移动组件负责角色朝向
    bUseControllerRotationPitch = false;
    bUseControllerRotationRoll = false;
    bUseControllerRotationYaw = false;
}
