
#ifndef ENGINE_H
#define ENGINE_H

#include <types.h>
#include <building.h>
#include <person.h>

typedef struct {
	f32 window_width;
	f32 window_height;

	f32 money_cooldown;
	f32 day_cooldown;
	f32 person_cooldown;

	BuildingKind selected_building;
	BuildingDesc *building_descriptions;
	BuildingInstance *building_instances;

	Person *persons;
} Engine;

Engine engine_create(void);

BuildingDesc engine_current_building(Engine *engine);

void engine_destroy(Engine *engine);	

#endif // ENGINE_H
