#pragma once
#include "Cross.h"
#include "Component.h"

namespace cross{

/*	Adds spatial properties to an Entity. Like position, rotation and scale in virtual world.
	Children objects will have related to parent properties and will be transformed with parents */
class Transform : public Component {
public:
	Transform();
	Transform(const Vector3D& position);

	bool Activate() override;
	void Deactivate() override;
	/* Full by per element object copy operation */
	Component* Clone() const override;

	/* Returns position of this object in a relative coordinates */
	Vector3D GetPosition() const;
	/* Returns position of this object in a world coordinates */
	Vector3D GetWorldPosition();
	/* Sets position of this object by 3D vector */
	void SetPosition(const Vector3D& pos);
	/* Sets position of this object by translation Matrix */
	void SetPosition(const Matrix& pos);

	/* Returns object scale as Vector3D where x, y, z components represent object scaling with x, y, z axis of object coordinate */
	Vector3D GetScale() const;
	/* Sets object scale by float, all object axis will be scaled with same value */
	void SetScale(float factor);
	/* Sets object scale by 2D vector */
	void SetScale(const Vector2D& scale);
	/* Sets object scale by 3D vector */
	void SetScale(const Vector3D& scale);
	/* Sets object scale by scale Matrix */
	void SetScale(const Matrix& scale);

	/* Returns object rotation as Quaternion. To get actual axis and angle use Quaternion::GetAxis() and Quaternion::GetAngle() */
	Quaternion GetRotate() const;
	/* Sets object rotation as axis and angle (in degrees) */
	void SetRotate(const Vector3D& axis, float angle);
	/* Sets object rotation by Quaternion, default representation of rotation */
	void SetRotate(const Quaternion& quat);
	/* Sets object rotation by rotation Matrix */
	void SetRotate(const Matrix& rotation);

	/* Rotates object in way to object's direction vector look at provided object */
	void LookAt(const Vector3D& object);

	/* Returns object direction vector. Object forwarding direction */
	Vector3D GetDirection() const;
	/* Returns world direction vector */
	Vector3D GetWorldDirection();
	/* Returns object forward vector. Same as direction vector */
	Vector3D GetForward() const;
	/* Returns local object right axis */
	Vector3D GetRight() const;
	/* Returns local object up axis */
	Vector3D GetUp() const;
	/* Sets object forward direction */
	void SetDirection(const Vector3D& direction);

	/* Returns object models Matrix. Usually need for shader calculation */
	const Matrix& GetModelMatrix();
	/* Returns world transform Matrix. Not fast and save function (all parents matrices must be multiplied and must exist) */
	const Matrix& GetWorldMatrix();

protected:
	Property<Vector3D> position		= Property<Vector3D>(this, "Position", Vector3D::Zero);
	Property<Vector3D> scale 		= Property<Vector3D>(this, "Scale", Vector3D(1.f));
	Property<Quaternion> rotation	= Property<Quaternion>(this, "Rotation", Quaternion::Identity);

	Matrix model		= Matrix::Identity;
	bool recalc_model	= true;
	Matrix world		= Matrix::Identity;
	bool recalc_world	= true;

	void ValueChanged();
	void InvalidateWorldMatrix();
};

}