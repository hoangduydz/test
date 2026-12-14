#pragma once
// Build-dependent values for King God Castle, package com.awesomepiece.castle.
// Source of every value: Cpp2IL 2022.1.0-pre-release.21 dump (diffable-cs) of the user's
// libil2cpp.so + global-metadata.dat (metadata v31.1, Unity 2022.3.62f3 read from a build-path
// string inside libil2cpp.so). Nothing here has been run in the game.
//
//   Rva      = offset from the libil2cpp.so load base. In this file the executable LOAD segment has
//              vaddr == file offset, so the Cpp2IL "RVA" and "Offset" are the same number.
//   FieldOff = byte offset of a field inside the il2cpp object (object header included).
//   Unset    = unknown; always test IsSet(), never compare with 0.
#include <array>
#include <cstddef>
#include <cstdint>

namespace kgc::build176_0_02 {

inline constexpr const char* kPackage = "com.awesomepiece.castle";
inline constexpr const char* kVersionName = "176.0.02";
inline constexpr int kVersionCode = 1155;
inline constexpr const char* kLibIl2cppSha256 = "10767698373ab14f62549166cc90939b624b254e751887ed97f5aa38a7de3120";
inline constexpr std::uint64_t kLibIl2cppSize = 116880832;
inline constexpr const char* kMetadataSha256 = "d5710d8ef52c65da927992aec09cb14a6f4f446fff5519a0f7f9f34e62cb50cb";

inline constexpr std::uint64_t kUnset = ~std::uint64_t{0};
struct Value {
    std::uint64_t v = kUnset;
    constexpr bool IsSet() const { return v != kUnset; }
};

// Methods (Rva). Source: Assembly-CSharp/GameManager.cs, AwesomeInt.cs.
inline constexpr Value Rva_GameManager_Get{0x32810C0};   // static GameManager Get()
inline constexpr Value Rva_AwesomeInt_Get{0x35F48B8};    // int AwesomeInt::Get()      this = AwesomeInt*
inline constexpr Value Rva_AwesomeInt_Set{0x35F4870};    // void AwesomeInt::Set(int)  this = AwesomeInt*

// Fields (FieldOff). Source: Assembly-CSharp/GameManager.cs, PlayerData.cs.
inline constexpr Value FieldOff_GameManager_data{0x118}; // PlayerData GameManager::data
inline constexpr Value FieldOff_PlayerData_heart{0x38};  // AwesomeInt; "stamina" is my reading of the name, unverified
inline constexpr Value FieldOff_PlayerData_gold{0x48};   // AwesomeInt
inline constexpr Value FieldOff_PlayerData_cash{0x58};   // AwesomeInt; "diamonds" is my reading of the name, unverified

// Byte fingerprints: the first 16 bytes at these RVAs in the user's libil2cpp.so. The runtime
// image must match before anything is called. Taken from the user's file, not from the running game.
struct Fingerprint {
    const char* name;
    std::uint64_t rva;
    std::array<std::uint8_t, 16> bytes;
};
inline constexpr std::array<Fingerprint, 4> kFingerprints{{
    {"GameManager_Get", 0x32810C0, {0xFE, 0x0F, 0x1E, 0xF8, 0xF4, 0x4F, 0x01, 0xA9, 0x14, 0xE8, 0x01, 0x90, 0xD3, 0xC1, 0x01, 0xB0}},
    {"AwesomeInt_Get", 0x35F48B8, {0xFE, 0x4F, 0xBF, 0xA9, 0x09, 0x28, 0x40, 0x29, 0x0B, 0x30, 0x40, 0x39, 0xE8, 0x03, 0x00, 0xAA}},
    {"AwesomeInt_Set", 0x35F4870, {0xFE, 0x0F, 0x1E, 0xF8, 0xF4, 0x4F, 0x01, 0xA9, 0xF3, 0x03, 0x01, 0x2A, 0xF4, 0x03, 0x00, 0xAA}},
    {"GameManager_AddGold", 0x3282600, {0xFF, 0x43, 0x02, 0xD1, 0xFE, 0x67, 0x05, 0xA9, 0xF8, 0x5F, 0x06, 0xA9, 0xF6, 0x57, 0x07, 0xA9}},
}};

}  // namespace kgc::build176_0_02
