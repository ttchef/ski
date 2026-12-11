
#include <building.h>
#include <assert.h>

typedef struct {
	const char *name;
	const char *model_path;
	f32 price;
} BuildingMetaInfo;

BuildingMetaInfo infos[BUILDING_KIND_COUNT] = {
	[BUILDING_KIND_HOUSE] = {
		.name = "Crazy House",
		.model_path = "assets/models/house.glb",
		.price = 400.0f,
	},
	[BUILDING_KIND_PALAST] = {
		.name = "Allmighty Palast",
		.model_path = "assets/models/palast.glb",
		.price = 1000.0f,
	}
};

void buildings_load(BuildingDesc *buildings, u32 count) {
	assert(count == BUILDING_KIND_COUNT);

	for (u32 i = 0; i < BUILDING_KIND_COUNT; i++) {
		BuildingMetaInfo info = infos[i];
		BuildingDesc *out = &buildings[i];


		out->model = LoadModel(info.model_path);
		out->name = info.name;
		out->price = info.price;
	}
}

void buildings_unload(BuildingDesc *buildings, u32 count) {
	assert(count == BUILDING_KIND_COUNT);

	for (u32 i = 0; i < BUILDING_KIND_COUNT; i++) {
		BuildingDesc *building = &buildings[i];

		UnloadModel(building->model);
	}	
}
