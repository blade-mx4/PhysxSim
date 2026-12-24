#include<iostream>
#include<thread>
#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
// #include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/PhysicsSystem.h>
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
    
    BoxCube = JPH::BodyCreationSettings (
        new JPH::BoxShape(JPH::Vec3(0.5f, 0.5f, 0.5f)) , // collision shape around the shape in the world 
        JPH::RVec3(0.0, 112.0, 0.0), // position  of the shape 
        JPH::Quat::sIdentity(),   // rotation 
        JPH::EMotionType::Dynamic, 
        Layers::MOVING 
    ) ;

}


JPH::BodyID Physics::simBox(){
    cube_id = body_interface.CreateAndAddBody(BoxCube ,JPH::EActivation::Activate) ; 
    body_interface.SetLinearVelocity(cube_id ,JPH::Vec3(0.0f,5.0f,0.0f)) ;
    return cube_id ; 
}
