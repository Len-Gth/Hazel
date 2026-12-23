#pragma once

#include "Hazel/Core/KeyCodes.hpp"

#include <imgui.h>

namespace Hazel
{
	inline static constexpr ImGuiKey ToImGuiKey(KeyCode keycode)
	{
		switch (keycode)
		{
		case KeyCode::Tab:          return ImGuiKey_Tab;
		case KeyCode::Left:         return ImGuiKey_LeftArrow;
		case KeyCode::Right:        return ImGuiKey_RightArrow;
		case KeyCode::Up:           return ImGuiKey_UpArrow;
		case KeyCode::Down:         return ImGuiKey_DownArrow;
		case KeyCode::PageUp:       return ImGuiKey_PageUp;
		case KeyCode::PageDown:     return ImGuiKey_PageDown;
		case KeyCode::Home:         return ImGuiKey_Home;
		case KeyCode::End:          return ImGuiKey_End;
		case KeyCode::Insert:       return ImGuiKey_Insert;
		case KeyCode::Delete:       return ImGuiKey_Delete;
		case KeyCode::Backspace:    return ImGuiKey_Backspace;
		case KeyCode::Space:        return ImGuiKey_Space;
		case KeyCode::Enter:        return ImGuiKey_Enter;
		case KeyCode::Escape:       return ImGuiKey_Escape;

		case KeyCode::Apostrophe:   return ImGuiKey_Apostrophe;
		case KeyCode::Comma:        return ImGuiKey_Comma;
		case KeyCode::Minus:        return ImGuiKey_Minus;
		case KeyCode::Period:       return ImGuiKey_Period;
		case KeyCode::Slash:        return ImGuiKey_Slash;
		case KeyCode::Semicolon:    return ImGuiKey_Semicolon;
		case KeyCode::Equal:        return ImGuiKey_Equal;
		case KeyCode::LeftBracket:  return ImGuiKey_LeftBracket;
		case KeyCode::Backslash:    return ImGuiKey_Backslash;
		case KeyCode::RightBracket: return ImGuiKey_RightBracket;
		case KeyCode::GraveAccent:  return ImGuiKey_GraveAccent;

		case KeyCode::World1:       return ImGuiKey_Oem102;

		case KeyCode::CapsLock:     return ImGuiKey_CapsLock;
		case KeyCode::ScrollLock:   return ImGuiKey_ScrollLock;
		case KeyCode::NumLock:      return ImGuiKey_NumLock;
		case KeyCode::PrintScreen:  return ImGuiKey_PrintScreen;
		case KeyCode::Pause:        return ImGuiKey_Pause;

		case KeyCode::KP0:          return ImGuiKey_Keypad0;
		case KeyCode::KP1:          return ImGuiKey_Keypad1;
		case KeyCode::KP2:          return ImGuiKey_Keypad2;
		case KeyCode::KP3:          return ImGuiKey_Keypad3;
		case KeyCode::KP4:          return ImGuiKey_Keypad4;
		case KeyCode::KP5:          return ImGuiKey_Keypad5;
		case KeyCode::KP6:          return ImGuiKey_Keypad6;
		case KeyCode::KP7:          return ImGuiKey_Keypad7;
		case KeyCode::KP8:          return ImGuiKey_Keypad8;
		case KeyCode::KP9:          return ImGuiKey_Keypad9;

		case KeyCode::KPDecimal:    return ImGuiKey_KeypadDecimal;
		case KeyCode::KPDivide:     return ImGuiKey_KeypadDivide;
		case KeyCode::KPMultiply:   return ImGuiKey_KeypadMultiply;
		case KeyCode::KPSubtract:   return ImGuiKey_KeypadSubtract;
		case KeyCode::KPAdd:        return ImGuiKey_KeypadAdd;
		case KeyCode::KPEnter:      return ImGuiKey_KeypadEnter;
		case KeyCode::KPEqual:      return ImGuiKey_KeypadEqual;

		case KeyCode::LeftShift:    return ImGuiKey_LeftShift;
		case KeyCode::LeftControl:  return ImGuiKey_LeftCtrl;
		case KeyCode::LeftAlt:      return ImGuiKey_LeftAlt;
		case KeyCode::LeftSuper:    return ImGuiKey_LeftSuper;
		case KeyCode::RightShift:   return ImGuiKey_RightShift;
		case KeyCode::RightControl: return ImGuiKey_RightCtrl;
		case KeyCode::RightAlt:     return ImGuiKey_RightAlt;
		case KeyCode::RightSuper:   return ImGuiKey_RightSuper;
		case KeyCode::Menu:         return ImGuiKey_Menu;

		case KeyCode::D0:           return ImGuiKey_0;
		case KeyCode::D1:           return ImGuiKey_1;
		case KeyCode::D2:           return ImGuiKey_2;
		case KeyCode::D3:           return ImGuiKey_3;
		case KeyCode::D4:           return ImGuiKey_4;
		case KeyCode::D5:           return ImGuiKey_5;
		case KeyCode::D6:           return ImGuiKey_6;
		case KeyCode::D7:           return ImGuiKey_7;
		case KeyCode::D8:           return ImGuiKey_8;
		case KeyCode::D9:           return ImGuiKey_9;

		case KeyCode::A:            return ImGuiKey_A;
		case KeyCode::B:            return ImGuiKey_B;
		case KeyCode::C:            return ImGuiKey_C;
		case KeyCode::D:            return ImGuiKey_D;
		case KeyCode::E:            return ImGuiKey_E;
		case KeyCode::F:            return ImGuiKey_F;
		case KeyCode::G:            return ImGuiKey_G;
		case KeyCode::H:            return ImGuiKey_H;
		case KeyCode::I:            return ImGuiKey_I;
		case KeyCode::J:            return ImGuiKey_J;
		case KeyCode::K:            return ImGuiKey_K;
		case KeyCode::L:            return ImGuiKey_L;
		case KeyCode::M:            return ImGuiKey_M;
		case KeyCode::N:            return ImGuiKey_N;
		case KeyCode::O:            return ImGuiKey_O;
		case KeyCode::P:            return ImGuiKey_P;
		case KeyCode::Q:            return ImGuiKey_Q;
		case KeyCode::R:            return ImGuiKey_R;
		case KeyCode::S:            return ImGuiKey_S;
		case KeyCode::T:            return ImGuiKey_T;
		case KeyCode::U:            return ImGuiKey_U;
		case KeyCode::V:            return ImGuiKey_V;
		case KeyCode::W:            return ImGuiKey_W;
		case KeyCode::X:            return ImGuiKey_X;
		case KeyCode::Y:            return ImGuiKey_Y;
		case KeyCode::Z:            return ImGuiKey_Z;

		case KeyCode::F1:           return ImGuiKey_F1;
		case KeyCode::F2:           return ImGuiKey_F2;
		case KeyCode::F3:           return ImGuiKey_F3;
		case KeyCode::F4:           return ImGuiKey_F4;
		case KeyCode::F5:           return ImGuiKey_F5;
		case KeyCode::F6:           return ImGuiKey_F6;
		case KeyCode::F7:           return ImGuiKey_F7;
		case KeyCode::F8:           return ImGuiKey_F8;
		case KeyCode::F9:           return ImGuiKey_F9;
		case KeyCode::F10:          return ImGuiKey_F10;
		case KeyCode::F11:          return ImGuiKey_F11;
		case KeyCode::F12:          return ImGuiKey_F12;
		case KeyCode::F13:          return ImGuiKey_F13;
		case KeyCode::F14:          return ImGuiKey_F14;
		case KeyCode::F15:          return ImGuiKey_F15;
		case KeyCode::F16:          return ImGuiKey_F16;
		case KeyCode::F17:          return ImGuiKey_F17;
		case KeyCode::F18:          return ImGuiKey_F18;
		case KeyCode::F19:          return ImGuiKey_F19;
		case KeyCode::F20:          return ImGuiKey_F20;
		case KeyCode::F21:          return ImGuiKey_F21;
		case KeyCode::F22:          return ImGuiKey_F22;
		case KeyCode::F23:          return ImGuiKey_F23;
		case KeyCode::F24:          return ImGuiKey_F24;

		default:                    return ImGuiKey_None;
		}
	}

	inline static constexpr KeyCode FromImGuiKey(ImGuiKey keycode)
	{
		switch (keycode)
		{
		case ImGuiKey_Tab:          return KeyCode::Tab;
		case ImGuiKey_LeftArrow:    return KeyCode::Left;
		case ImGuiKey_RightArrow:   return KeyCode::Right;
		case ImGuiKey_UpArrow:      return KeyCode::Up;
		case ImGuiKey_DownArrow:    return KeyCode::Down;
		case ImGuiKey_PageUp:       return KeyCode::PageUp;
		case ImGuiKey_PageDown:     return KeyCode::PageDown;
		case ImGuiKey_Home:         return KeyCode::Home;
		case ImGuiKey_End:          return KeyCode::End;
		case ImGuiKey_Insert:       return KeyCode::Insert;
		case ImGuiKey_Delete:       return KeyCode::Delete;
		case ImGuiKey_Backspace:    return KeyCode::Backspace;
		case ImGuiKey_Space:        return KeyCode::Space;
		case ImGuiKey_Enter:        return KeyCode::Enter;
		case ImGuiKey_Escape:       return KeyCode::Escape;

		case ImGuiKey_Apostrophe:   return KeyCode::Apostrophe;
		case ImGuiKey_Comma:        return KeyCode::Comma;
		case ImGuiKey_Minus:        return KeyCode::Minus;
		case ImGuiKey_Period:       return KeyCode::Period;
		case ImGuiKey_Slash:        return KeyCode::Slash;
		case ImGuiKey_Semicolon:    return KeyCode::Semicolon;
		case ImGuiKey_Equal:        return KeyCode::Equal;
		case ImGuiKey_LeftBracket:  return KeyCode::LeftBracket;
		case ImGuiKey_Backslash:    return KeyCode::Backslash;
		case ImGuiKey_RightBracket: return KeyCode::RightBracket;
		case ImGuiKey_GraveAccent:  return KeyCode::GraveAccent;

		case ImGuiKey_Oem102:       return KeyCode::World1;

		case ImGuiKey_CapsLock:     return KeyCode::CapsLock;
		case ImGuiKey_ScrollLock:   return KeyCode::ScrollLock;
		case ImGuiKey_NumLock:      return KeyCode::NumLock;
		case ImGuiKey_PrintScreen:  return KeyCode::PrintScreen;
		case ImGuiKey_Pause:        return KeyCode::Pause;

		case ImGuiKey_Keypad0:      return KeyCode::KP0;
		case ImGuiKey_Keypad1:      return KeyCode::KP1;
		case ImGuiKey_Keypad2:      return KeyCode::KP2;
		case ImGuiKey_Keypad3:      return KeyCode::KP3;
		case ImGuiKey_Keypad4:      return KeyCode::KP4;
		case ImGuiKey_Keypad5:      return KeyCode::KP5;
		case ImGuiKey_Keypad6:      return KeyCode::KP6;
		case ImGuiKey_Keypad7:      return KeyCode::KP7;
		case ImGuiKey_Keypad8:      return KeyCode::KP8;
		case ImGuiKey_Keypad9:      return KeyCode::KP9;

		case ImGuiKey_KeypadDecimal:  return KeyCode::KPDecimal;
		case ImGuiKey_KeypadDivide:   return KeyCode::KPDivide;
		case ImGuiKey_KeypadMultiply: return KeyCode::KPMultiply;
		case ImGuiKey_KeypadSubtract: return KeyCode::KPSubtract;
		case ImGuiKey_KeypadAdd:      return KeyCode::KPAdd;
		case ImGuiKey_KeypadEnter:    return KeyCode::KPEnter;
		case ImGuiKey_KeypadEqual:    return KeyCode::KPEqual;

		case ImGuiKey_LeftShift:    return KeyCode::LeftShift;
		case ImGuiKey_LeftCtrl:     return KeyCode::LeftControl;
		case ImGuiKey_LeftAlt:      return KeyCode::LeftAlt;
		case ImGuiKey_LeftSuper:    return KeyCode::LeftSuper;
		case ImGuiKey_RightShift:   return KeyCode::RightShift;
		case ImGuiKey_RightCtrl:    return KeyCode::RightControl;
		case ImGuiKey_RightAlt:     return KeyCode::RightAlt;
		case ImGuiKey_RightSuper:   return KeyCode::RightSuper;
		case ImGuiKey_Menu:         return KeyCode::Menu;

		case ImGuiKey_0:            return KeyCode::D0;
		case ImGuiKey_1:            return KeyCode::D1;
		case ImGuiKey_2:            return KeyCode::D2;
		case ImGuiKey_3:            return KeyCode::D3;
		case ImGuiKey_4:            return KeyCode::D4;
		case ImGuiKey_5:            return KeyCode::D5;
		case ImGuiKey_6:            return KeyCode::D6;
		case ImGuiKey_7:            return KeyCode::D7;
		case ImGuiKey_8:            return KeyCode::D8;
		case ImGuiKey_9:            return KeyCode::D9;

		case ImGuiKey_A:            return KeyCode::A;
		case ImGuiKey_B:            return KeyCode::B;
		case ImGuiKey_C:            return KeyCode::C;
		case ImGuiKey_D:            return KeyCode::D;
		case ImGuiKey_E:            return KeyCode::E;
		case ImGuiKey_F:            return KeyCode::F;
		case ImGuiKey_G:            return KeyCode::G;
		case ImGuiKey_H:            return KeyCode::H;
		case ImGuiKey_I:            return KeyCode::I;
		case ImGuiKey_J:            return KeyCode::J;
		case ImGuiKey_K:            return KeyCode::K;
		case ImGuiKey_L:            return KeyCode::L;
		case ImGuiKey_M:            return KeyCode::M;
		case ImGuiKey_N:            return KeyCode::N;
		case ImGuiKey_O:            return KeyCode::O;
		case ImGuiKey_P:            return KeyCode::P;
		case ImGuiKey_Q:            return KeyCode::Q;
		case ImGuiKey_R:            return KeyCode::R;
		case ImGuiKey_S:            return KeyCode::S;
		case ImGuiKey_T:            return KeyCode::T;
		case ImGuiKey_U:            return KeyCode::U;
		case ImGuiKey_V:            return KeyCode::V;
		case ImGuiKey_W:            return KeyCode::W;
		case ImGuiKey_X:            return KeyCode::X;
		case ImGuiKey_Y:            return KeyCode::Y;
		case ImGuiKey_Z:            return KeyCode::Z;

		case ImGuiKey_F1:           return KeyCode::F1;
		case ImGuiKey_F2:           return KeyCode::F2;
		case ImGuiKey_F3:           return KeyCode::F3;
		case ImGuiKey_F4:           return KeyCode::F4;
		case ImGuiKey_F5:           return KeyCode::F5;
		case ImGuiKey_F6:           return KeyCode::F6;
		case ImGuiKey_F7:           return KeyCode::F7;
		case ImGuiKey_F8:           return KeyCode::F8;
		case ImGuiKey_F9:           return KeyCode::F9;
		case ImGuiKey_F10:          return KeyCode::F10;
		case ImGuiKey_F11:          return KeyCode::F11;
		case ImGuiKey_F12:          return KeyCode::F12;
		case ImGuiKey_F13:          return KeyCode::F13;
		case ImGuiKey_F14:          return KeyCode::F14;
		case ImGuiKey_F15:          return KeyCode::F15;
		case ImGuiKey_F16:          return KeyCode::F16;
		case ImGuiKey_F17:          return KeyCode::F17;
		case ImGuiKey_F18:          return KeyCode::F18;
		case ImGuiKey_F19:          return KeyCode::F19;
		case ImGuiKey_F20:          return KeyCode::F20;
		case ImGuiKey_F21:          return KeyCode::F21;
		case ImGuiKey_F22:          return KeyCode::F22;
		case ImGuiKey_F23:          return KeyCode::F23;
		case ImGuiKey_F24:          return KeyCode::F24;

		default:                    return KeyCode::None;
		}
	}
}