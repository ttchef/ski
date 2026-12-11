
#ifndef BUILDING_H
#define BUILDING_H

#include <types.h>

#include <raylib.h>

typedef enum {
	BUILDING_KIND_HOUSE,
	BUILDING_KIND_PALAST,
	BUILDING_KIND_COUNT,
} BuildingKind;

typedef struct {
	const char *name;
	Model model;
	f32 price;
} BuildingDesc;

typedef struct {
	BuildingKind kind;
	Vector3 position;
} BuildingInstance;

// NOTE: Count is used for validating
void buildings_load(BuildingDesc *buildings, u32 count);

void buildings_unload(BuildingDesc *buildings, u32 count);

#endif // BUILDING_H
