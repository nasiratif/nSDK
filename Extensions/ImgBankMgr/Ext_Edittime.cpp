#include "Ext.hpp"

#ifdef EXT_EDITOR
/*

---------- EDITTIME-ONLY FUNCTIONS ----------

*/

void FUSION_API Extension::API::GetObjInfos(mv* mV, EditData* edPtr, tchar* ObjName, tchar* ObjAuthor, tchar* ObjCopyright, tchar* ObjComment, tchar* ObjHttp)
{
#pragma EXT_EXPORT_GETOBJINFOS
	static const std::size_t length = 255 * sizeof(tchar);
	static const std::size_t lengthComment = 1024 * sizeof(tchar);

	StringCbCopy(ObjName, length, EXT_NAME);
	StringCbCopy(ObjAuthor, length, EXT_AUTHOR);
	StringCbCopy(ObjCopyright, length, EXT_COPYRIGHT);
	StringCbCopy(ObjComment, lengthComment, EXT_COMMENT);
	StringCbCopy(ObjHttp, length, EXT_HTTP);
}

const tchar* FUSION_API Extension::API::GetHelpFileName()
{
#pragma EXT_EXPORT_GETHELPFILENAME
	return EXT_HELP_FILENAME;
}


#ifdef EXT_USE_PNG_ICON
int32 FUSION_API Extension::API::MakeIconEx(mv* mV, cSurface* pIconSf, tchar* lpName, OI* oiPtr, EditData* edPtr)
{
#pragma EXT_EXPORT_MAKEICONEX
	// Default PNG implementation:
	if (pngIconSurf)
	{
		pIconSf->Clone(*pngIconSurf);
		return 0;
	}
	else
	{
		return 1;
	}
}
#endif


bool32 FUSION_API Extension::API::GetProperties(mv* mV, EditData* edPtr, bool32 bMasterItem)
{
#pragma EXT_EXPORT_GETPROPERTIES
	return nSDK::Exports::GetProperties(mV, edPtr, bMasterItem);
}

void FUSION_API Extension::API::ReleaseProperties(mv* mV, EditData* edPtr, bool32 bMasterItem)
{
#pragma EXT_EXPORT_RELEASEPROPERTIES
}


LPARAM FUSION_API Extension::API::GetPropCreateParam(mv* mV, EditData* edPtr, uint32 nPropID)
{
#pragma EXT_EXPORT_GETPROPCREATEPARAM
	return NULL;
}

void FUSION_API Extension::API::ReleasePropCreateParam(mv* mV, EditData* edPtr, uint32 nPropID, LPARAM lParam)
{
#pragma EXT_EXPORT_RELEASEPROPCREATEPARAM
}


void FUSION_API Extension::API::SetPropValue(mv* mV, EditData* edPtr, uint32 nPropID, CPropValue* lParam)
{
#pragma EXT_EXPORT_SETPROPVALUE
}

CPropValue* FUSION_API Extension::API::GetPropValue(mv* mV, EditData* edPtr, uint32 nPropID)
{
#pragma EXT_EXPORT_GETPROPVALUE
	return NULL;
}

void FUSION_API Extension::API::SetPropCheck(mv* mV, EditData* edPtr, uint32 nPropID, bool32 nCheck)
{
#pragma EXT_EXPORT_SETPROPCHECK
}

bool32 FUSION_API Extension::API::GetPropCheck(mv* mV, EditData* edPtr, uint32 nPropID)
{
#pragma EXT_EXPORT_GETPROPCHECK
	return FALSE;
}

bool32 FUSION_API Extension::API::EditProp(mv* mV, EditData* edPtr, uint32 nPropID)
{
#pragma EXT_EXPORT_EDITPROP
	return FALSE;
}

bool32 FUSION_API Extension::API::IsPropEnabled(mv* mV, EditData* edPtr, uint32 nPropID)
{
#pragma EXT_EXPORT_ISPROPENABLED
	return TRUE;
}


void FUSION_API Extension::API::InitParameter(mv* mV, int16 code, paramExt* pExt)
{
#pragma EXT_EXPORT_INITPARAMETER
}


void FUSION_API Extension::API::EditParameter(mv* mV, int16 code, paramExt* pExt)
{
#pragma EXT_EXPORT_EDITPARAMETER
}

void FUSION_API Extension::API::GetParameterString(mv* mV, int16 code, paramExt* pExt, tchar* pDest, int16 size)
{
#pragma EXT_EXPORT_GETPARAMETERSTRING
}


int32 FUSION_API Extension::API::CreateObject(mv* mV, LO* loPtr, EditData* edPtr)
{
#pragma EXT_EXPORT_CREATEOBJECT
	return 0;
}

void FUSION_API Extension::API::RemoveObject(mv* mV, LO* loPtr, EditData* edPtr, uint16 cpt)
{
#pragma EXT_EXPORT_REMOVEOBJECT
}


void FUSION_API Extension::API::DuplicateObject(mv* mV, OI* oiPtr, EditData* edPtr)
{
#pragma EXT_EXPORT_DUPLICATEOBJECT
}

void FUSION_API Extension::API::PutObject(mv* mV, LO* loPtr, EditData* edPtr, uint16 cpt)
{
#pragma EXT_EXPORT_PUTOBJECT
}

bool32 FUSION_API Extension::API::EditObject(mv* mV, OI* oiPtr, LO* loPtr, EditData* edPtr)
{
#pragma EXT_EXPORT_EDITOBJECT
	return FALSE;
}



void FUSION_API Extension::API::EditorDisplay(mv* mV, OI* oiPtr, LO* loPtr, EditData* edPtr, RECT* rc)
{
#pragma EXT_EXPORT_EDITORDISPLAY
	// Example:
	auto frameSurf = WinGetSurface((int32)mV->mvIdEditWin);
	if (frameSurf)
	{
		auto width = rc->right - rc->left;
		auto height = rc->bottom - rc->top;

#ifdef EXT_USE_PNG_ICON
		// Draw PNG icon:
		if (pngIconSurf)
			pngIconSurf->Blit(*frameSurf, rc->left, rc->top, BMODE_TRANSP, BOP_COPY);
#else
		// Draw BMP icon:
		cSurface* proto;
		if (GetSurfacePrototype(&proto, 32, ST_MEMORY, SD_DIB))
		{
			cSurface iconSurf;
			iconSurf.Create(width, height, proto);
			iconSurf.LoadImage(nSDK::hInst, EXO_IMAGE, LI_REMAP);
			iconSurf.Blit(*frameSurf, rc->left, rc->top, BMODE_TRANSP, BOP_COPY);
		}
#endif
	}
}

/*
bool32 FUSION_API Extension::API::SetEditSize(mv* mV, EditData* edPtr, int32 cx, int32 cy)
{
#pragma EXT_EXPORT_SETEDITSIZE
	edPtr->swidth = cx;
	edPtr->sheight = cy;
	return TRUE;
}
*/

void FUSION_API Extension::API::GetObjectRect(mv* mV, RECT* rc, LO* loPtr, EditData* edPtr)
{
#pragma EXT_EXPORT_GETOBJECTRECT
	rc->right = rc->left + 32; // edPtr->swidth
	rc->bottom = rc->top + 32; // edPtr->sheight
}


bool32 FUSION_API Extension::API::IsTransparent(mv* mV, LO* loPtr, EditData* edPtr, int32 dx, int32 dy)
{
#pragma EXT_EXPORT_ISTRANSPARENT
	return FALSE;
}


void FUSION_API Extension::API::PrepareToWriteObject(mv* mV, EditData* edPtr, OI* adoi)
{
#pragma EXT_EXPORT_PREPARETOWRITEOBJECT
}


bool32 FUSION_API Extension::API::UsesFile(mv* mV, tchar* fileName)
{
#pragma EXT_EXPORT_USESFILE
	return FALSE;
}

void FUSION_API Extension::API::CreateFromFile(mv* mV, tchar* fileName, EditData* edPtr)
{
#pragma EXT_EXPORT_CREATEFROMFILE
}


bool32 FUSION_API Extension::API::GetFilters(mv* mV, EditData* edPtr, dword dwFlags, void* pReserved)
{
#pragma EXT_EXPORT_GETFILTERS
	return FALSE;
}

/*

------ TEXT FUNCTIONS (OEFLAG_TEXT) ------

---- These functions are only used with	OEFLAG_TEXT

*/

dword FUSION_API Extension::API::GetTextCaps(mv* mV, EditData* edPtr)
{
#pragma EXT_EXPORT_GETTEXTCAPS
	return 0; // (TEXT_ALIGN_LEFT | TEXT_ALIGN_HCENTER | TEXT_ALIGN_RIGHT | TEXT_ALIGN_TOP | TEXT_ALIGN_VCENTER | TEXT_ALIGN_BOTTOM | TEXT_FONT | TEXT_COLOR);
}

bool32 FUSION_API Extension::API::SetTextFont(mv* mV, EditData* edPtr, LOGFONT* plf, const tchar* pStyle)
{
#pragma EXT_EXPORT_SETTEXTFONT
	return TRUE;
}

bool32 FUSION_API Extension::API::GetTextFont(mv* mV, EditData* edPtr, LOGFONT* plf, tchar* pStyle, uint32 cbSize)
{
#pragma EXT_EXPORT_GETTEXTFONT
	return TRUE;
}

void FUSION_API Extension::API::SetTextClr(mv* mV, EditData* edPtr, COLORREF color)
{
#pragma EXT_EXPORT_SETTEXTCLR
}

COLORREF FUSION_API Extension::API::GetTextClr(mv* mV, EditData* edPtr)
{
#pragma EXT_EXPORT_GETTEXTCLR
	return 0;
}

void FUSION_API Extension::API::SetTextAlignment(mv* mV, EditData* edPtr, dword dwAlignFlags)
{
#pragma EXT_EXPORT_SETTEXTALIGNMENT
}

dword FUSION_API Extension::API::GetTextAlignment(mv* mV, EditData* edPtr)
{
#pragma EXT_EXPORT_GETTEXTALIGNMENT
	return 0;
}

/*

------ A/C/E INFORMATION FUNCTIONS ------

*/


HMENU FUSION_API Extension::API::GetActionMenu(mv* mV, OI* oiPtr, EditData* edPtr)
{
#pragma EXT_EXPORT_GETACTIONMENU
	return nSDK::Exports::GetActionMenu(mV, oiPtr, edPtr);
}

HMENU FUSION_API Extension::API::GetConditionMenu(mv* mV, OI* oiPtr, EditData* edPtr)
{
#pragma EXT_EXPORT_GETCONDITIONMENU
	return nSDK::Exports::GetConditionMenu(mV, oiPtr, edPtr);
}

HMENU FUSION_API Extension::API::GetExpressionMenu(mv* mV, OI* oiPtr, EditData* edPtr)
{
#pragma EXT_EXPORT_GETEXPRESSIONMENU
	return nSDK::Exports::GetExpressionMenu(mV, oiPtr, edPtr);
}


int16 FUSION_API Extension::API::GetActionCodeFromMenu(mv* mV, int16 menuId)
{
#pragma EXT_EXPORT_GETACTIONCODEFROMMENU
	return nSDK::Exports::GetActionCodeFromMenu(mV, menuId);
}

int16 FUSION_API Extension::API::GetConditionCodeFromMenu(mv* mV, int16 menuId)
{
#pragma EXT_EXPORT_GETCONDITIONCODEFROMMENU
	return nSDK::Exports::GetConditionCodeFromMenu(mV, menuId);
}

int16 FUSION_API Extension::API::GetExpressionCodeFromMenu(mv* mV, int16 menuId)
{
#pragma EXT_EXPORT_GETEXPRESSIONCODEFROMMENU
	return nSDK::Exports::GetExpressionCodeFromMenu(mV, menuId);
}


void FUSION_API Extension::API::GetActionTitle(mv* mV, int16 code, int16 param, tchar* strBuf, int16 maxLen)
{
#pragma EXT_EXPORT_GETACTIONTITLE
	return nSDK::Exports::GetActionTitle(mV, code, param, strBuf, maxLen);
}

void FUSION_API Extension::API::GetConditionTitle(mv* mV, int16 code, int16 param, tchar* strBuf, int16 maxLen)
{
#pragma EXT_EXPORT_GETCONDITIONTITLE
	return nSDK::Exports::GetConditionTitle(mV, code, param, strBuf, maxLen);
}

void FUSION_API Extension::API::GetExpressionTitle(mv* mV, int16 code, int16 param, tchar* strBuf, int16 maxLen)
{
#pragma EXT_EXPORT_GETEXPRESSIONTITLE
	return nSDK::Exports::GetExpressionTitle(mV, code, param, strBuf, maxLen);
}


void FUSION_API Extension::API::GetActionString(mv* mV, int16 code, tchar* strPtr, int16 maxLen)
{
#pragma EXT_EXPORT_GETACTIONSTRING
	return nSDK::Exports::GetActionString(mV, code, strPtr, maxLen);
}

void FUSION_API Extension::API::GetConditionString(mv* mV, int16 code, tchar* strPtr, int16 maxLen)
{
#pragma EXT_EXPORT_GETCONDITIONSTRING
	return nSDK::Exports::GetConditionString(mV, code, strPtr, maxLen);
}

void FUSION_API Extension::API::GetExpressionString(mv* mV, int16 code, tchar* strPtr, int16 maxLen)
{
#pragma EXT_EXPORT_GETEXPRESSIONSTRING
	return nSDK::Exports::GetExpressionString(mV, code, strPtr, maxLen);
}

void FUSION_API Extension::API::GetExpressionParam(mv* mV, int16 code, int16 param, tchar* strBuf, int16 maxLen)
{
#pragma EXT_EXPORT_GETEXPRESSIONPARAM
	return nSDK::Exports::GetExpressionParam(mV, code, param, strBuf, maxLen);
}


infosEventsV2* FUSION_API Extension::API::GetActionInfos(mv* mV, int16 code)
{
#pragma EXT_EXPORT_GETACTIONINFOS
	return nSDK::Exports::GetActionInfos(mV, code);
}

infosEventsV2* FUSION_API Extension::API::GetConditionInfos(mv* mV, int16 code)
{
#pragma EXT_EXPORT_GETCONDITIONINFOS
	return nSDK::Exports::GetConditionInfos(mV, code);
}

infosEventsV2* FUSION_API Extension::API::GetExpressionInfos(mv* mV, int16 code)
{
#pragma EXT_EXPORT_GETEXPRESSIONINFOS
	return nSDK::Exports::GetExpressionInfos(mV, code);
}


/*

------ PUSH/POP BUILD ------

*/

/*
bool32 FUSION_API Extension::API::PushBuild(EditData* edPtr, mv* mV, int32 count, dword buildType, dword flags)
{
#pragma EXT_EXPORT_PUSHBUILD
	// Example:
	// if (count > 0)
	//	 return FALSE; // only run this routine for the first object in the app
	//
	// make some temporary build modifications..
	return FALSE;
}
*/

/*
bool32 FUSION_API Extension::API::PopBuild(EditData* edPtr, mv* mV, int32 count, dword buildType, dword flags)
{
#pragma EXT_EXPORT_POPBUILD
	// Example:
	// if (count > 0)
	//	 return FALSE; // only run this routine for the first object in the app
	//
	// undo temporary build modifications..
	return FALSE;
}
*/

/*

------ CHANGE SCALE ------

*/

/*
bool32 FUSION_API Extension::API::ChangeScale(mv* mV, EditData* edPtr, float64 scaleX, float64 scaleY)
{
#pragma EXT_EXPORT_CHANGESCALE
	// Example:
	edPtr->width *= scaleX;
	edPtr->height *= scaleY;
	return TRUE;
}
*/

/*

------ EXPORTER-SPECIFIC FUNCTIONS ------

*/

/*
void FUSION_API Extension::API::PrepareAndroidBuild(mv* mV, EditData* edPtr, const wchar* androidBuildPath)
{
#pragma EXT_EXPORT_PREPAREANDROIDBUILD
}
*/

/*
bool32 FUSION_API Extension::API::PrepareUWPBuild(mv* mV, EditData* edPtr, int32 buildType, const wchar* uwpBuildPath, const wchar* uwpProjectName)
{
#pragma EXT_EXPORT_PREPAREUWPBUILD
	return FALSE;
}
*/

/*
bool32 FUSION_API Extension::API::PrepareFlexBuild(mv* mV, EditData* edPtr, const wchar* flexBuildPath)
{
#pragma EXT_EXPORT_PREPAREFLEXBUILD
	return FALSE;
}
*/

/*
bool32 FUSION_API Extension::API::PrepareHtml5Build(EditData* edPtr, mv* mV, int32 count, int32 buildType, dword flags, const wchar* indexHTMLPath, const wchar* sourceFolderPath, const wchar* mediaFolderPath, const wchar* runtimeHTML5Path, const wchar* sourceFolderName, const wchar* mediaFolderName, const wchar* html5ProjectName, const wchar* jsCompileScriptPath, const wchar* tempSrcFolderPath, int32 appWidth, int32 appHeight)
{
#pragma EXT_EXPORT_PREPAREHTML5BUILD
	return FALSE;
}
*/

#endif