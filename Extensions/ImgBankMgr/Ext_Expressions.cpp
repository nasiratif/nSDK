#include "Ext.hpp"

long FUSION_API Extension::Expressions::GetImageElementCount(RunData* rdPtr, long param)
{
	return Bank_GetEltCount(rdPtr->rHo.hoAdRunHeader->rhIdAppli, BK_IMGS);
}

long FUSION_API Extension::Expressions::GetCurrentImageIDFromObject(RunData* rdPtr, long param)
{
	auto rhPtr = rdPtr->rHo.hoAdRunHeader;
	auto fixedValue = CNC_GetFirstExpressionParameter(rdPtr, param, TYPE_INT);
	auto listIndex = fixedValue & 0xFFFF; // derived from LproFromFixed
	if (listIndex >= rhPtr->rhMaxObjects)
		return 0;

	auto roPtr = (RunObject*)rdPtr->rHo.hoAdRunHeader->rhObjectList[listIndex].oblOffset;
	if (roPtr->roHo.hoOEFlags & OEFLAG_SPRITES)
		return roPtr ? roPtr->roc.rcImage : 0;
	else
		return 0;
}


long FUSION_API Extension::Expressions::GetImageHotspotX(RunData* rdPtr, long param)
{
	auto imageID = CNC_GetFirstExpressionParameter(rdPtr, param, TYPE_INT);

	Img img;
	return GetImageInfos(rdPtr->rHo.hoAdRunHeader->rhIdAppli, imageID, &img) ? img.imgXSpot : 0;
}

long FUSION_API Extension::Expressions::GetImageHotspotY(RunData* rdPtr, long param)
{
	auto imageID = CNC_GetFirstExpressionParameter(rdPtr, param, TYPE_INT);

	Img img;
	return GetImageInfos(rdPtr->rHo.hoAdRunHeader->rhIdAppli, imageID, &img) ? img.imgYSpot : 0;
}


long FUSION_API Extension::Expressions::GetImageActionX(RunData* rdPtr, long param)
{
	auto imageID = CNC_GetFirstExpressionParameter(rdPtr, param, TYPE_INT);

	Img img;
	return GetImageInfos(rdPtr->rHo.hoAdRunHeader->rhIdAppli, imageID, &img) ? img.imgXAction : 0;
}

long FUSION_API Extension::Expressions::GetImageActionY(RunData* rdPtr, long param)
{
	auto imageID = CNC_GetFirstExpressionParameter(rdPtr, param, TYPE_INT);

	Img img;
	return GetImageInfos(rdPtr->rHo.hoAdRunHeader->rhIdAppli, imageID, &img) ? img.imgYAction : 0;
}


long FUSION_API Extension::Expressions::GetImageWidth(RunData* rdPtr, long param)
{
	auto imageID = CNC_GetFirstExpressionParameter(rdPtr, param, TYPE_INT);

	Img img;
	return GetImageInfos(rdPtr->rHo.hoAdRunHeader->rhIdAppli, imageID, &img) ? img.imgWidth : 0;
}

long FUSION_API Extension::Expressions::GetImageHeight(RunData* rdPtr, long param)
{
	auto imageID = CNC_GetFirstExpressionParameter(rdPtr, param, TYPE_INT);

	Img img;
	return GetImageInfos(rdPtr->rHo.hoAdRunHeader->rhIdAppli, imageID, &img) ? img.imgHeight : 0;
}

long FUSION_API Extension::Expressions::GetImageSize(RunData* rdPtr, long param)
{
	auto imageID = CNC_GetFirstExpressionParameter(rdPtr, param, TYPE_INT);

	Img img;
	return GetImageInfos(rdPtr->rHo.hoAdRunHeader->rhIdAppli, imageID, &img) ? img.imgSize : 0;
}


long FUSION_API Extension::Expressions::GetImageFormat(RunData* rdPtr, long param)
{
	auto imageID = CNC_GetFirstExpressionParameter(rdPtr, param, TYPE_INT);

	Img img;
	return GetImageInfos(rdPtr->rHo.hoAdRunHeader->rhIdAppli, imageID, &img) ? img.imgFormat : 0;
}
