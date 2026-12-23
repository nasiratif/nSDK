#pragma once
#include <nSDK.hpp>

// General includes can be placed here:
// -----
#include "Resource.h"
// -----

// DEFINES:
// -----
// Define extension information here:
// ---
#define EXT_IDENTIFIER 'IBM^'
#define EXT_NAME _T("Image Bank Manager")
#define EXT_AUTHOR _T("Nassic :)")
#define EXT_COPYRIGHT _T("\u00A9 Nasir \"Nassic\" W.")
#define EXT_COMMENT _T("Get information about loaded images, and unload them from memory if needed. (v0.2)")
#define EXT_HTTP _T("https://community.clickteam.com/member/893/")
#define EXT_HELP_FILENAME NULL
// If your extension depends on specific DLLs then you should define them here and Fusion will embed them automatically into the built app
// The DLL files must be placed in the Fusion root folder, Extensions folder, and Data\Runtime
// If your extension is Unicode you must append the Unicode directory to those paths
// Example: { _T("MyFirstDll.dll"), _T("MySecondDll.dll"), NULL }
// Must end witn NULL
#define EXT_DEPENDENCIES { NULL }
// Version of your extension, you should increment this for every version of your extension
// Important for property migration!
#define EXT_VERSION 1

// Minimum build of Fusion your extension is permitted to run in (e.g, 296)
#define	EXT_MIN_BUILD EXT_DEFAULT_MIN_BUILD
// Set to 1 if MMF2/CF2.5 developer only
#define EXT_DEVONLY 0

// OEFLAGs for this extension (see stock SDK docs)
#define EXT_OEFLAGS 0
// OEPREFs for this extension (see stock SDK docs)
#define EXT_OEPREFS 0
// Window procedure priority; see stock SDK docs
#define EXT_WINDOWPROC_PRIORITY 100
// ---
// -----

namespace Extension
{
	// EDITTIME OBJECT DATA:
	// Variables must be initialized in CreateObject
	// Pointers shouldn't be stored here as this entire structure is serialized to disk (in the MFA)
	// Everything must be plain data only!
	// -----
	struct EditData : nSDK::EditDataBase {};
	// -----

	// RUNTIME OBJECT DATA:
	// Variables must be initialized in CreateRunObject
	// -----
	struct RunData : nSDK::RunDataBase
	{
		// rCom rc; // OEFLAG_MOVEMENTS or OEFLAG_ANIMATIONS
		// rMvt rm; // OEFLAG_MOVEMENTS
		// rAni ra; // OEFLAG_ANIMATIONS
		// rSpr rs; // OEFLAG_SPRITES
		// rVal rv; // OEFLAG_VALUES
	};
	// -----

	// PROPERTY IDs
	// -----
	enum PropID : uint32
	{
		PropID_Start = PROPID_EXTITEM_CUSTOM_FIRST, // Fusion requires that extension property IDs begin with this
	};
	// -----

	namespace Actions
	{
		// int16 FUSION_API ExampleAction(RunData* rdPtr, long param1, long param2);

		int16 FUSION_API UnloadImageFromObject(RunData* rdPtr, long param1, long param2);
		int16 FUSION_API UnloadAllImagesFromObject(RunData* rdPtr, long param1, long param2);
		int16 FUSION_API UnloadImageFromID(RunData* rdPtr, long param1, long param2);
	}

	namespace Conditions
	{
		// long FUSION_API ExampleCondition(RunData* rdPtr, long param1, long param2);
	}

	namespace Expressions
	{
		// long FUSION_API ExampleExpression(RunData* rdPtr, long param);

		long FUSION_API GetImageElementCount(RunData* rdPtr, long param);
		long FUSION_API GetCurrentImageIDFromObject(RunData* rdPtr, long param);

		long FUSION_API GetImageHotspotX(RunData* rdPtr, long param);
		long FUSION_API GetImageHotspotY(RunData* rdPtr, long param);

		long FUSION_API GetImageActionX(RunData* rdPtr, long param);
		long FUSION_API GetImageActionY(RunData* rdPtr, long param);

		long FUSION_API GetImageWidth(RunData* rdPtr, long param);
		long FUSION_API GetImageHeight(RunData* rdPtr, long param);
		long FUSION_API GetImageSize(RunData* rdPtr, long param);

		long FUSION_API GetImageFormat(RunData* rdPtr, long param);
	}

#if defined(EXT_EDITOR) && defined(EXT_USE_PNG_ICON)
	extern cSurface* pngIconSurf;
#endif
}