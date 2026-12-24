#include "player.h"
#include"../GameLib/game_lib.h"

using namespace GameLib;
using namespace GameLib::input;



//アニメ情報(コマ数は素材どおり)
const Player::AnimInfo Player::animInfo[AnimMax] =
{
	{  8, 0.12f, true  },	//Idle
	{ 10, 0.08f, true  },	//Walk
	{ 10, 0.06f, true  },	//Run
	{  4, 0.07f, false },	//Jump
	{  5, 0.08f, false },	//Fall
};
GameLib::Sprite* Player::animSpr[AnimMax] = {};

//画像の読み込み(パスは実際の置き場所に合わせて変更してください)
void Player::LoadSprites()
{
	animSpr[AnimIdle] = sprite_load(L"./Data/Images/Player/01.Idle.png");
	animSpr[AnimWalk] = sprite_load(L"./Data/Images/Player/02.Walk.png");
	animSpr[AnimRun] = sprite_load(L"./Data/Images/Player/03.Run.png");
	animSpr[AnimJump] = sprite_load(L"./Data/Images/Player/04.Jump.png");
	animSpr[AnimFall] = sprite_load(L"./Data/Images/Player/05.Fall.png");
}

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
	anim = AnimIdle;
	frameIndex = 0;
	animaTimer = 0.0f;
	scale = VECTOR2(2.5, 2.5);			//32pxのキャラを4倍(128px)で表示
	baseScale = VECTOR2(2.5, 2.5);
	texPos = VECTOR2(0, 0);
	texSize = VECTOR2(160, 160);	//1コマの大きさ
	pivot = VECTOR2(80, 96);		//足元(画像の上から96px、横は中央)
	colorA = VECTOR4(1, 1, 1, 1);
	stillDim = 0.0f;
	stillAlpha = 0.0f;

	
}

Player::~Player()
{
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

	//----横移動----
	velocity.x = move * speedX;
	if (move > 0.0f)      Direction = 1.0f;
	else if (move < 0.0f) Direction = -1.0f;

	//----ジャンプ----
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

	//----重力----
	velocity.y += gravity * elapsedTime;
	if (velocity.y > maxFallSpeed) velocity.y = maxFallSpeed;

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

//アニメの切り替え(同じアニメなら何もしない)
void Player::SetAnim(AnimId id)
{
	if (anim == id) return;
	anim = id;
	frameIndex = 0;
	animaTimer = 0.0f;
}

//コマ送り(Update → 足場の判定(Landed) の後に呼ぶこと)
void Player::UpdateAnimation(float elapsedTime)
{
	//---- 状態からアニメを選ぶ ----
	if (!isGround)
	{
		SetAnim(velocity.y < 0.0f ? AnimJump : AnimFall);
	}
	else if (fabsf(velocity.x) > speedX * 0.6f)
	{
		SetAnim(AnimRun);			//しっかり動いているとき
	}
	else if (fabsf(velocity.x) > 1.0f)
	{
		SetAnim(AnimWalk);			//スティックを少し倒したとき
	}
	else
	{
		SetAnim(AnimIdle);
	}

	//---- コマを進める ----
	const AnimInfo& a = animInfo[anim];
	animaTimer += elapsedTime;
	while (animaTimer >= a.frameTime)
	{
		animaTimer -= a.frameTime;
		frameIndex++;
		if (frameIndex >= a.frameCount)
		{
			frameIndex = a.loop ? 0 : a.frameCount - 1;
		}
	}

	//コマは縦に並んでいるので、yを進める
	texPos.x = 0.0f;
	texPos.y = frameIndex * texSize.y;
}

//描画(ワールド座標)
void Player::Render()
{
	sprite_render(animSpr[anim],
		pos.x, pos.y, scale.x, scale.y,
		texPos.x, texPos.y, texSize.x, texSize.y,
		pivot.x, pivot.y, 0.0f,
		colorA.x, colorA.y, colorA.z, colorA.w,
		true);
}

//player.cpp
void Player::ReleaseSprites()
{
	for (int i = 0; i < AnimMax; i++)
	{
		safe_delete(animSpr[i]);      //解放して nullptr にする
	}
}