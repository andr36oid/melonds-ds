// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "config/types.hpp"
#include <string_view>

namespace MelonDsDs {
    inline constexpr char StartSlotKey[] = "melonds_starting_layout";
    inline constexpr char ProminentKey[] = "melonds_swap_screen";
    inline constexpr char SwapModeKey[] = "melonds_swap_screen_mode";

    // Slots describe the base arrangement. A temporary swap never edits them.
    constexpr ScreenLayout OtherScreen(ScreenLayout l) noexcept {
        using L = ScreenLayout;
        switch (l) {
            case L::TopBottom: return L::BottomTop;
            case L::BottomTop: return L::TopBottom;
            case L::LeftRight: return L::RightLeft;
            case L::RightLeft: return L::LeftRight;
            case L::TopOnly: return L::BottomOnly;
            case L::BottomOnly: return L::TopOnly;
            case L::HybridTop: return L::HybridBottom;
            case L::HybridBottom: return L::HybridTop;
            case L::FlippedHybridTop: return L::FlippedHybridBottom;
            case L::FlippedHybridBottom: return L::FlippedHybridTop;
            case L::LargescreenTop: return L::LargescreenBottom;
            case L::LargescreenBottom: return L::LargescreenTop;
            case L::FlippedLargescreenTop: return L::FlippedLargescreenBottom;
            case L::FlippedLargescreenBottom: return L::FlippedLargescreenTop;
            default: return l; // Rotations exchange matrices instead.
        }
    }

    struct SwapControl {
        bool bottom = false;
        bool hold = false;
        bool temporary = false;
        bool pressed = false;

        bool Swapped() const noexcept { return bottom != temporary; }

        void Configure(bool reverse, bool whileHeld) noexcept {
            if (reverse != bottom || hold != whileHeld) {
                bottom = reverse;
                hold = whileHeld;
                temporary = hold && pressed;
            }
        }

        bool Poll(bool down) noexcept {
            const bool before = Swapped();
            if (hold) temporary = down;
            else if (down && !pressed) temporary = !temporary;
            pressed = down;
            return before != Swapped();
        }
    };

    // Never leave a partial edit in the frontend's global or core options.
    template<class Set, class Save>
    bool PersistLayout(Set set, Save save, const char* oldSlot, const char* oldScreen,
                       unsigned index) {
        if (index >= 8) return false;
        const char slot[] = {static_cast<char>('1' + index), 0};
        if (!set(StartSlotKey, slot)) return false;
        if (set(ProminentKey, "Top")) {
            if (save()) return true;
            set(ProminentKey, oldScreen);
        }
        set(StartSlotKey, oldSlot);
        return false;
    }
}
