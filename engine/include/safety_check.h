// Owner: Sehrish
// After a burn the satellite is on a new road.
// Does the new road make it come close to somebody else?
#pragma once
#include "types.h"
#include "dynamic_array.h"
#include "sgp4_wrapper.h"

// 'moved' is the satellite with the burn. 'predictors' holds every object (the old roads).
// satIndex = place of the satellite in the array. partnerIndex = the object of the event
// we are trying to avoid (it is not counted as new).
// A close approach is NEW if the moved satellite comes closer than missLimit to an object
// and the original satellite did not.
bool hasNewCloseApproach(const OrbitPredictor& moved, int satIndex,
                         const DynamicArray<OrbitPredictor>& predictors, int partnerIndex,
                         double fromTime, double toTime, double stepSeconds,
                         double cellSize, double missLimit);
