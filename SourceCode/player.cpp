#include "player.h"
#include"../GameLib/game_lib.h"

using namespace GameLib;
using namespace GameLib::input;

Player::Player()
{
	hp = 100;
	maxHp = hp;
	attack = 5;
	pos = VECTOR2(0, 0);
	speedX = 300.0f;  
	velocity = VECTOR2(0, 0);
	gravity = 2400.0f;
	jumpPower = 900.0f;
	maxFallSpeed = 1500.0f;
	canJumpCount = 1;
	jumpCount = 0;
	isGround = false;
	Direction = 1.0f;     
	atkCool = 0;
	atkInterval = 0;
	atkrange = 0;
	combo = 0;
	comboTimer = 0.0f;
	invincible = 4.0f;
	isInvincible = true;
	//描画関係
	scale = VECTOR2(1, 1);			
	baseScale = VECTOR2(1, 1);		
	texPos = VECTOR2(1, 1);			
	texSize = VECTOR2(1, 1);		
	pivot = VECTOR2(1, 1);			
	colorA = VECTOR4(1, 1, 1, 1);	
	sprNo=0;						
	frameCount=0;					
	frameTime=0.3f;			
	animaTimer=0.0f;				
	texWidth=24.0f;					
	stillDim=0.0f;					
	stillAlpha=0.0f;				
} 

void Player::Update(float elapsedTime)
{
	//---- 入力 ----
	float move = 0.0f;
	if (STATE(0) & PAD_RIGHT) move += 1.0f;
	if (STATE(0) & PAD_LEFT)  move -= 1.0f;

	//スティック(デッドゾーン0.2)
	float stick = getPadState(0)->leftX;
	if (fabsf(stick) > 0.2f) move = stick;

	bool jumpTrg = (TRG(0) & PAD_TRG1) != 0;
	bool jumpRelease = (TRG_RELEASE(0) & PAD_TRG1) != 0;

	//---- 横移動 ----
	velocity.x = move * speedX;
	if (move > 0.0f)      Direction = 1.0f;
	else if (move < 0.0f) Direction = -1.0f;

	//---- ジャンプ ----
	if (jumpTrg && jumpCount < canJumpCount)
	{
		velocity.y = -jumpPower;     //Y軸は下がプラスなので上向きはマイナス
		jumpCount++;
		isGround = false;
	}
	if (jumpRelease)
	{
		CutJump();                   //ボタンを離したら上昇を弱める(可変ジャンプ)
	}

	//---- 重力 ----
	velocity.y += gravity * elapsedTime;
	if (velocity.y > maxFallSpeed) velocity.y = maxFallSpeed;

	//---- 移動 ----
	pos.x += velocity.x * elapsedTime;
	pos.y += velocity.y * elapsedTime;

	//足場に乗っていれば、この後の当たり判定でLandedが呼ばれて true に戻る
	isGround = false;

	//---- 向きに合わせて左右反転 ----
	scale.x = baseScale.x * Direction;
}

//着地(足場の上面のY座標を渡す)
void Player::Landed(float groundY)
{
	pos.y = groundY;
	velocity.y = 0.0f;
	isGround = true;
	jumpCount = 0;
}

//ジャンプ中断(上昇中だけ速度を半分にする)
void Player::CutJump()
{
	if (velocity.y < 0.0f) velocity.y *= 0.5f;
}

//コマ送り
void Player::UpdateAnimation(float elapsedTime, float texWidth)
{
	animaTimer += elapsedTime;
	if (animaTimer >= frameTime)		//frameTime（一コマの時間)に到達したら
	{
		texPos.x += texWidth;			//コマの横幅分画像を進める
		animaTimer = 0.0f;
		if (texPos.x >= texWidth * frameCount) { texPos.x = 0; }
	}
}