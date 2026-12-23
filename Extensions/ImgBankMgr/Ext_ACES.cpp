#include "Ext.hpp"

using namespace Extension;

namespace nSDK
{
#ifdef EXT_EDITOR
	// MENUS:
	// Each vector item contains:
	// - A/C/E ID (code) (ignored for sub-menus)
	// - Title string
	// - Enabled/disabled flag
	// -----
	std::vector<ACEMenu> actionMenus =
	{
		{ 0, ACE_TEXT("Unload image from object"), true },
		{ 1, ACE_TEXT("Unload all images from object"), true },
		{ 2, ACE_TEXT("Unload image from ID"), true },
	};
	std::vector<ACEMenu> conditionMenus =
	{
	};
	std::vector<ACEMenu> expressionMenus =
	{
		{ 0, ACE_TEXT("Get image element count"), true },
		{ 1, ACE_TEXT("Get image ID from object"), true },
		EXT_MENU_SEPERATOR,
		{ 2, ACE_TEXT("Get image X hotspot"), true },
		{ 3, ACE_TEXT("Get image Y hotspot"), true },
		EXT_MENU_SEPERATOR,
		{ 4, ACE_TEXT("Get image X action point"), true },
		{ 5, ACE_TEXT("Get image Y action point"), true },
		EXT_MENU_SEPERATOR,
		{ 6, ACE_TEXT("Get image width"), true },
		{ 7, ACE_TEXT("Get image height"), true },
		{ 8, ACE_TEXT("Get image size"), true },
		EXT_MENU_SEPERATOR,
		{ 9, ACE_TEXT("Get image format"), true }
	};
	// -----
#endif

	// DEFINITIONS:
	// Each vector item contains:
	// - A/C/E ID (code) (should match the corresponding menu ID)
	// - Display string
	// - Condition flags (not used in actions/expressions)
	// - Pointer to A/C/E function
	// - Parameters:
	//		- Data type
	//		- Title string
	// -----
	std::vector<ACE> actionDefinitions =
	{
		{
			0, ACE_TEXT("Unload image from %0"), NULL, Actions::UnloadImageFromObject,
			{
				{ DataType_Object, ACE_TEXT("Object") }
			}
		},
		{
			1, ACE_TEXT("Unload all images from %0"), NULL, Actions::UnloadAllImagesFromObject,
			{
				{ DataType_Object, ACE_TEXT("Object") }
			}
		},
		{
			2, ACE_TEXT("Unload image ID #%0"), NULL, Actions::UnloadImageFromID,
			{
				{ DataType_Number, ACE_TEXT("Image ID (these are 1-based)") }
			}
		}
	};
	std::vector<ACE> conditionDefinitions =
	{
	};
	// Note that the only acceptable data types for expressions are Numbers and Strings
	std::vector<ACE> expressionDefinitions =
	{
		{
			0, ACE_TEXT("ImageElementCount("), DataType_Number, Expressions::GetImageElementCount,
			{
			},
		},
		{
			1, ACE_TEXT("CurrentImageIDFromObject("), DataType_Number, Expressions::GetCurrentImageIDFromObject,
			{
				{ DataType_Number, ACE_TEXT("Fixed value of object") }
			}
		},

		{
			2, ACE_TEXT("ImageXHotspot("), DataType_Number, Expressions::GetImageHotspotX,
			{
				{ DataType_Number, ACE_TEXT("Image ID (these are 1-based)") }
			},
		},
		{
			3, ACE_TEXT("ImageYHotspot("), DataType_Number, Expressions::GetImageHotspotY,
			{
				{ DataType_Number, ACE_TEXT("Image ID (these are 1-based)") }
			},
		},

		{
			4, ACE_TEXT("ImageXActionPoint("), DataType_Number, Expressions::GetImageActionX,
			{
				{ DataType_Number, ACE_TEXT("Image ID (these are 1-based)") }
			},
		},
		{
			5, ACE_TEXT("ImageYActionPoint("), DataType_Number, Expressions::GetImageActionY,
			{
				{ DataType_Number, ACE_TEXT("Image ID (these are 1-based)") }
			},
		},

		{
			6, ACE_TEXT("ImageWidth("), DataType_Number, Expressions::GetImageWidth,
			{
				{ DataType_Number, ACE_TEXT("Image ID (these are 1-based)") }
			},
		},
		{
			7, ACE_TEXT("ImageHeight("), DataType_Number, Expressions::GetImageHeight,
			{
				{ DataType_Number, ACE_TEXT("Image ID (these are 1-based)") }
			},
		},
		{
			8, ACE_TEXT("ImageSize("), DataType_Number, Expressions::GetImageSize,
			{
				{ DataType_Number, ACE_TEXT("Image ID (these are 1-based)") }
			},
		},

		{
			9, ACE_TEXT("ImageFormat("), DataType_Number, Expressions::GetImageFormat,
			{
				{ DataType_Number, ACE_TEXT("Image ID (these are 1-based)") }
			},
		},
	};
	// -----
}