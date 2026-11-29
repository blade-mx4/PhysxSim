#pragma once 
#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <thread>


struct PhysxEngine{ 

} ;

namespace Layers { 
    static constexpr JPH::ObjectLayer NON_MOVING = 0 ;
    static constexpr JPH::ObjectLayer MOVING = 1 ;
    static constexpr JPH::ObjectLayer NUM_LAYERs = 2 ;
}

class ObjectLayers