#include<iostream>
#include<thread>
#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
// #include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
// #include<glm/glm.hpp>
// #include <glm/gtc/matrix_transform.hpp>
#include <thread>
#include "Physics.h"
// #include "../Libs/Render.h"

/*
Jolt Setup From the Hello World Currently dont Knw the details but would learn it later
*/

bool ObjectLayerPairFilterImpl::ShouldCollide(JPH::ObjectLayer inObject1, JPH::ObjectLayer inObject2) const {
    switch (inObject1){
    case Layers::NON_MOVING:
        return inObject2 == Layers::MOVING; // Non moving only collides with moving
    case Layers::MOVING:
        return true; // Moving collides with everything
    default:
        JPH_ASSERT(false);
        return false;
    }
}

bool ObjectVsBroadPhaseLayerFilterImpl::ShouldCollide(JPH::ObjectLayer inLayer1 ,JPH::BroadPhaseLayer inLayer2) const {
    switch (inLayer1){
		case Layers::NON_MOVING:
			return inLayer2 == BroadPhaseLayers::MOVING;
		case Layers::MOVING:
			return true;
		default:
			JPH_ASSERT(false);
			return false;
		}
	
}

// ================= Physics Engine ====================== // 

JoltRuntime::JoltRuntime(){
    JPH::RegisterDefaultAllocator() ; // create register allocator 
    JPH::Factory::sInstance = new JPH::Factory(); // factory responsible for instances of classes 
    JPH::RegisterTypes() ;
}

Physics::Physics() { // learnt to use class initalizer list to add parameters to constructors 
    std::cout<<"Initalizing Physics Env "<<"\n" ;  

	physics.Init(cMaxBodies, cNumBodyMutexes, cMaxBodyPairs, cMaxContactConstraints, broad_phase_layer_interface, object_vs_broadphase_layer_filter, object_vs_object_layer_filter);
    physics.SetGravity(JPH::Vec3(0.0f, -9.81f ,0.0f)) ; //setting gravity in the env 

        
    EnvFloor = JPH::BodyCreationSettings(
        new JPH::BoxShape(JPH::Vec3(FLOOR_HALFs, 0.5f, FLOOR_HALFs)) ,
        JPH::RVec3(0.0, FLOOR_TOPs -0.5f , 0.0), // position  of the shape 
        JPH::Quat::sIdentity(),   // rotation 
        JPH::EMotionType::Static, // Motion Type   
        Layers::NON_MOVING 
    ) ;
    FloorID = body_interface.CreateAndAddBody(EnvFloor ,JPH::EActivation::DontActivate) ;
    
}

// ================= Body Adding Later ==================== //
/*
*Under Development 
*/

JPH::BodyCreationSettings OBJect::CreateOBJ(){
    
    OBJ = JPH::BodyCreationSettings(
        new JPH::BoxShape(JPH::Vec3(0.5f, 0.5f, 0.5f)) ,
        JPH::RVec3(Pos),             // position  of the shape 
        JPH::Quat::sIdentity(),     // rotation 
        JPH::EMotionType::Dynamic, // Motion Type   
        Layers::MOVING 
    );

    OBJ.mRestitution =  OBJ_Restitution ;
    OBJ.mFriction = OBJ_Friction ;
    OBJ.mLinearDamping = OBJ_LinearDamp ;
    return OBJ ; 
   
}


JPH::BodyID OBJect::SimBody(Physics *phy){
    OBJ_ID = phy->body_interface.CreateAndAddBody(OBJ,JPH::EActivation::Activate);
    phy->body_interface.SetLinearVelocity(OBJ_ID,JPH::Vec3(OBJ_Velocity)) ;
    return OBJ_ID ;
} ; 