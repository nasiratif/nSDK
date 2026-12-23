#include "Ext.hpp"

/*

---------- UTILITY FUNCTIONS ----------

*/

// Enumerate all objects in the frame, and trigger a callback function for each
// The callback function should return false to terminate further enumeration, in which case this function will also return false
bool EnumObjects(RunHeader* rhPtr, const std::function<bool(headerObject*, uintptr)>& func, uintptr context)
{
	// Note that rhObjectList is not a contiguous list 
	// (i.e, if there's Object1, Object2, Object3 and Object2 is destroyed, Object2 is set to NULL rather than being erased) 
	for (int i = 0; i < rhPtr->rhMaxObjects; ++i)
	{
		auto hoPtr = rhPtr->rhObjectList[i].oblOffset;
		if (hoPtr && !func(hoPtr, context))
			return false;
	}
	return true;
}

// Enumerate all frames in an object's animation, and trigger a callback function for each
// The callback function should return false to terminate further enumeration, in which case this function will also return false
bool EnumAnimFrames(headerObject* hoPtr, const std::function<bool(headerObject*, word, uintptr)>& func, uintptr context)
{
	if (hoPtr->hoOEFlags & OEFLAG_ANIMATIONS)
	{
		auto roc = hoPtr->hoCommon;
		auto animHeader = (AnimHeader*)((char*)roc + roc->ocAnimations);
		for (word a = 0; a < animHeader->ahAnimMax; ++a)
		{
			auto animOffset = animHeader->ahOffsetToAnim[a];
			if (animOffset < 0) // will be negative if it's unused
				continue;

			auto anim = (Anim*)((byte*)animHeader + animOffset);
			for (word d = 0; d < 32; ++d)
			{
				auto dirOffset = anim->anOffsetToDir[d];
				if (dirOffset < 0) // can be negative too
					continue;

				auto dir = (AnimDirection*)((byte*)anim + dirOffset);
				for (word f = 0; f < dir->adNumberOfFrame; ++f)
					if (!func(hoPtr, dir->adFrame[f], context))
						return false;
			}
		}
	}
	else if (hoPtr->hoOEFlags & OEFLAG_SPRITES) // could be a non-Active object not using OEFLAG_ANIMATIONS 
	{
		return func(hoPtr, ((RunObject*)hoPtr)->roc.rcImage, context);
	}
	
	return true;
}

/*

---------- ACTIONS ----------

*/

int16 FUSION_API Extension::Actions::UnloadImageFromObject(RunData* rdPtr, long param1, long param2)
{
	auto roPtr = (RunObject*)param1;
	if (roPtr->roHo.hoFlags & HOF_DESTROYED) // better to be safe than sorry; if it's already destroyed we don't wanna fiddle with it
		return 0;

	auto appli = rdPtr->rHo.hoAdRunHeader->rhIdAppli;
	auto imageID = roPtr->roc.rcImage;
	UnloadImageFromID(rdPtr, imageID, 0);
	return 0;
}

int16 FUSION_API Extension::Actions::UnloadAllImagesFromObject(RunData* rdPtr, long param1, long param2)
{
	auto hoPtr = (headerObject*)param1;
	if (hoPtr->hoFlags & HOF_DESTROYED)
		return 0;

	std::vector<word> imageIDs;
	imageIDs.reserve(32);
	// Retrieve all image IDs used by this animation:
	EnumAnimFrames(hoPtr,
		[](headerObject* hoPtr, word imageID, uintptr imageIDs)
		{
			((std::vector<word>*)imageIDs)->emplace_back(imageID);
			return true;
		}, (uintptr)&imageIDs
	);
	for (word imageID : imageIDs)
		UnloadImageFromID(rdPtr, imageID, param2);

	return 0;
}

int16 FUSION_API Extension::Actions::UnloadImageFromID(RunData* rdPtr, long param1, long param2)
{
	auto numImages = Bank_GetEltCount(rdPtr->rHo.hoAdRunHeader->rhIdAppli, BK_IMGS);
	if (param1 < 0 || param1 > numImages) // image bank IDs are 1-based, apparently..
		return 0;

	// Enumerate through all objects and destroy each that may be using this image ID:
	EnumObjects(rdPtr->rHo.hoAdRunHeader, [](headerObject* hoPtr, uintptr unloadedImageID)
		{
			EnumAnimFrames(hoPtr, [](headerObject* hoPtr, word imageID, uintptr unloadedImageID)
				{
					if (imageID == unloadedImageID)
					{
						// Destroy the object, since it'll be in an undefined state now that we deleted it's image.
						// The RunData cast is fine as only rHo will be accessed, and that is always present no matter how RunData is defined
						callRunTimeFunction(((RunData*)hoPtr), RFUNCTION_DESTROY, 0, 0);
						hoPtr->hoFlags |= HOF_DESTROYED; // because callRunTimeFunction won't set that for us :|
						return false;
					}
					else
					{
						return true;
					}
				}, unloadedImageID
			);
			return true;
		}, param1
	);
	// NB: DelImage does not work if a backdrop is using the image.
	// I'm yet to figure out a proper way to remove backdrops so
	// that's one limitation for now.
	DelImage(rdPtr->rHo.hoAdRunHeader->rhIdAppli, param1);
	return 0;
}
