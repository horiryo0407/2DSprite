#include "Transform.h"
#include <DirectXMath.h>
using namespace DirectX;

//XMMATRIX Transform::GetMatrix() const
//{
//    return matScale_ * matRotate_ * matTranslate_;
//}

Transform::Transform()
    : position_(0.0f, 0.0f, 0.0f),
    rotate_(0.0f, 0.0f, 0.0f),
    scale_(1.0f, 1.0f, 1.0f)
{
    Calclation();
}

Transform::~Transform()
{
}

void Transform::Calclation()
{
    // 移動行列
    matTranslate_ = XMMatrixTranslation(position_.x, position_.y, position_.z);

    // 回転行列（ラジアンで指定）
    XMMATRIX rotX = XMMatrixRotationX(rotate_.x);
    XMMATRIX rotY = XMMatrixRotationY(rotate_.y);
    XMMATRIX rotZ = XMMatrixRotationZ(rotate_.z);
    matRotate_ = rotZ * rotX * rotY; // 回転順序は Z→X→Y

    // 拡大行列
    matScale_ = XMMatrixScaling(scale_.x, scale_.y, scale_.z);
}

XMMATRIX Transform::GetWorldMatrix() const
{
    // スケール → 回転 → 平行移動 の順に掛ける
    return matScale_ * matRotate_ * matTranslate_;
}