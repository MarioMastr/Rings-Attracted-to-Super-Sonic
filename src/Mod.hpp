#pragma once
#include "Game.hpp"

namespace GameAPI::RSDK {
    // Layout-compatible replacement for GameAPI's C++ StateMachine<T>, for use in structs that mirror
    // entities/objects from a game written against the *C* GameAPI (e.g. the Sonic Mania decompilation).
    //
    // The C++ StateMachine<T> stores a member-function pointer (16 bytes on Itanium ABI) plus a timer and
    // priority (24 bytes total), whereas the C game declares states as `StateMachine(name)`, which expands to a
    // plain `void (*name)(void)` (8 bytes). Using StateMachine<T> in a mirrored struct therefore shifts the
    // offset of every field after it, so the mod reads/writes the wrong memory. This type is exactly one
    // function pointer, so it keeps the struct layout identical to the game's.
    template <typename T> struct CStateMachine {
        void (*state)();

        template <typename E> static RSDK_FORCE_INLINE void (*ToFunc(void (E::*ptr)()))()
        {
            // takes the code pointer out of a member function pointer without the compiler interfering :]
            // (states obtained via Mod::PublicFunctions::Get only ever have their code pointer filled in)
            union {
                void (E::*in)();
                void (*out)();
            } u;
            u.in = ptr;
            return u.out;
        }

        RSDK_FORCE_INLINE void Init() { state = nullptr; }

        RSDK_FORCE_INLINE void Set(void (*other)()) { state = other; }
        RSDK_FORCE_INLINE void Set(std::nullptr_t) { state = nullptr; }
        template <typename E> RSDK_FORCE_INLINE void Set(void (E::*other)()) { state = ToFunc(other); }
        template <typename E> RSDK_FORCE_INLINE void Set(void (E::**other)()) { state = ToFunc(*other); }

        RSDK_FORCE_INLINE bool32 Matches(void (*other)()) const { return state == other; }
        RSDK_FORCE_INLINE bool32 Matches(std::nullptr_t) const { return state == nullptr; }
        template <typename E> RSDK_FORCE_INLINE bool32 Matches(void (E::*other)()) const { return state == ToFunc(other); }
        template <typename E> RSDK_FORCE_INLINE bool32 Matches(void (E::**other)()) const { return state == ToFunc(*other); }
    };

    static_assert(sizeof(CStateMachine<void>) == sizeof(void (*)()), "CStateMachine must be the size of a C function pointer");
}

#define RSDK_SELF(obj)  auto *self = (obj *)sceneInfo->entity
#define RSDK_SELF_GEN() GameObject::Entity *self = (GameObject::Entity *)sceneInfo->entity

