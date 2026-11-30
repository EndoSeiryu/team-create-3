#ifndef COMMON_H
#define COMMON_H

// 画面の大きさ
#define SCREEN_W 1920
#define SCREEN_H 1080

// シーンのラベル
#define SCENE_NONE   -1
#define SCENE_TITLE  0
#define SCENE_GAME	 1
#define SCENE_RESULT 2

// 変数の宣言
extern int curScene;
extern int nextScene;

//  関数ポインタ
float(* const ToRadian)(float) = DirectX::XMConvertToRadians;  // 角度をラジアンに
float(* const ToDegree)(float) = DirectX::XMConvertToDegrees;  // ラジアンを角度に


#endif //COMMON_H