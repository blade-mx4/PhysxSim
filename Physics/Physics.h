#pragma once
#include<thread> 
#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include<glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

constexpr float FLOOR_HALFs= 25.0f ; 
constexpr float FLOOR_TOPs = 1.4f ;

namespace Layers{
	static constexpr JPH::ObjectLayer NON_MOVING = 0 ; 
	static constexpr JPH::ObjectLayer MOVING = 1 ; 
	static constexpr JPH::ObjectLayer NUM_LAYERS = 2 ;
}


namespace BroadPhaseLayers{
	static constexpr JPH::BroadPhaseLayer NON_MOVING(0) ;
	static constexpr JPH::BroadPhaseLayer MOVING(1) ; 
	static constexpr JPH::uint NUM_LAYERS(2) ; 
}

class ObjectLayerPairFilterImpl : public JPH::ObjectLayerPairFilter{ // class to determine if 2 objLayers collide
	public : 
		virtual bool ShouldCollide(JPH::ObjectLayer inObject1,JPH::ObjectLayer inObject2)const override ;
} ;

class BPLayerInterfaceImpl final : public JPH::BroadPhaseLayerInterface{
public: // had to define it here 
    BPLayerInterfaceImpl(){
        mObjectToBroadPhase[Layers::NON_MOVING] = BroadPhaseLayers::NON_MOVING;
        mObjectToBroadPhase[Layers::MOVING]     = BroadPhaseLayers::MOVING;
    }

    JPH::uint GetNumBroadPhaseLayers() const override
    {
        return BroadPhaseLayers::NUM_LAYERS;
    }

    JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer inLayer) const override
    {
        JPH_ASSERT(inLayer < Layers::NUM_LAYERS);
        return mObjectToBroadPhase[inLayer];
    }

#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
    const char *GetBroadPhaseLayerName(JPH::BroadPhaseLayer inLayer) const override {
        switch ((JPH::BroadPhaseLayer::Type)inLayer){
	        case (JPH::BroadPhaseLayer::Type)BroadPhaseLayers::NON_MOVING: return "NON_MOVING";
        	case (JPH::BroadPhaseLayer::Type)BroadPhaseLayers::MOVING:     return "MOVING";
        default: JPH_ASSERT(false); return "INVALID";
        }
    }
#endif

private:
    JPH::BroadPhaseLayer mObjectToBroadPhase[Layers::NUM_LAYERS];
};


class ObjectVsBroadPhaseLayerFilterImpl : public JPH::ObjectVsBroadPhaseLayerFilter{ // class that determines if an object layer collide with a broad phase
	public : 
		virtual bool ShouldCollide(JPH::ObjectLayer Layer_1 ,JPH::BroadPhaseLayer Layer_2) const override ; 
};


struct JoltRuntime { /* Would hv to add Deconstructors and use smart pointers */
	JoltRuntime() ;
	// ~JoltRuntime() ;
} ;


class Physics {
	JoltRuntime EnvRuntime ;
	public : 
		JPH::PhysicsSystem physics ;
		JPH::BodyInterface &body_interface{physics.GetBodyInterface()} ; 
		JPH::BodyCreationSettings BoxCube{} ;
		JPH::BodyID cube_id{} ;    
		JPH::TempAllocatorImpl temp_allocator{10 * 1024 * 1024}; // had to use this to prevent most vex parsing in c++ 
	    JPH::JobSystemThreadPool job_system{cMaxJobs ,cMaxPhysicsBarriers , 0 }; // 0 for single threaded


		Physics() ;
		// ~Physics() ; // coming for u later 
		// JPH::BodyID simBox() ;

	private : 
		static constexpr JPH::uint cMaxBodies{1024} ;
		static constexpr JPH::uint cNumBodyMutexes{0} ;
		static constexpr JPH::uint cMaxBodyPairs{1024} ;
		static constexpr JPH::uint cMaxContactConstraints{1024} ;
		
		static constexpr int cMaxJobs{2048} ;
		static constexpr int  cMaxPhysicsBarriers{8} ;
		
		JPH::BodyCreationSettings EnvFloor{} ;
		JPH::BodyID FloorID{} ;
		BPLayerInterfaceImpl broad_phase_layer_interface ;
		ObjectVsBroadPhaseLayerFilterImpl object_vs_broadphase_layer_filter;
		ObjectLayerPairFilterImpl object_vs_object_layer_filter;
		
} ;

  
class OBJect { // class to load objects 
	public : 
		JPH::Vec3 Pos{} ; //  Object Inital Position
		JPH::BodyID OBJ_ID{} ;  
		JPH::Vec3 OBJ_Velocity{} ;
		float OBJ_Restitution {} ;   // the resoltuion of the obj after contact with the body 
		float OBJ_Friction{} ;		// the friction of the body  ;
		float OBJ_LinearDamp{} ;   //
		
		JPH::BodyCreationSettings CreateOBJ() ;
		JPH::BodyID SimBody(Physics *phy ) ;
	private : 
		JPH::BodyCreationSettings OBJ{} ;
		
} ;

