// ----------------------------------------------------------------------- //
//
// MODULE  : ScreenSubroutinesPad.h
//
// PURPOSE : MODERN.md CL-26: the controller on the subroutine screen, as
//			 the client's pad code (tron20src/xinput/clientpad.cpp) sees it.
//			 Modern build only. Self-contained: clientpad.cpp is compiled
//			 as a part of GameClientShell.cpp, which does not have the
//			 screen's include paths.
//
// ----------------------------------------------------------------------- //

#ifndef __SCREEN_SUBROUTINES_PAD_H
#define __SCREEN_SUBROUTINES_PAD_H

#ifdef TRON20SRC_MODERN

// The buttons pressed this frame
enum
{
	SUBPAD_A		= 0x0001,
	SUBPAD_B		= 0x0002,
	SUBPAD_X		= 0x0004,
	SUBPAD_Y		= 0x0008,
	SUBPAD_LB		= 0x0010,
	SUBPAD_RB		= 0x0020,
	SUBPAD_LT		= 0x0040,
	SUBPAD_RT		= 0x0080,
	SUBPAD_BACK		= 0x0100,
	SUBPAD_START	= 0x0200,
};

// The results of SubroutinesPad_Update
enum
{
	SUBPAD_NOT_UP = 0,		// the screen is not up: the menus' keys
	SUBPAD_DONE,			// the screen took the input
	SUBPAD_ESCAPE,			// the screen asks for Escape (close it, or its popup)
};

// Is the screen up (and no message box over it)?
bool SubroutinesPad_IsUp();

// Each frame while it is up: nArrowKey the arrow key that the d-pad or the
// left stick gives this frame (0: none; it repeats), dwActions SUBPAD_*,
// fStickX/Y the right stick (-1..1 past its dead zone, y up).
int SubroutinesPad_Update(int nArrowKey, unsigned long dwActions, float fStickX, float fStickY,
	float fFrameTime, bool bConnected);

#endif

#endif // __SCREEN_SUBROUTINES_PAD_H
