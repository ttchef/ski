
#include <engine.h>
#include <darray.h>

#include <stdlib.h>

Engine engine_create(void) {
	Engine engine = {
		.window_width = 800.0f,
		.window_height = 600.0f,
	};

	engine.building_descriptions = malloc(sizeof(BuildingDesc) * BUILDING_KIND_COUNT);
	engine.building_instances = darray_malloc(sizeof(BuildingInstance), 10);

	buildings_load(engine.building_descriptions, BUILDING_KIND_COUNT);

	engine.persons = darray_malloc(sizeof(Person), 100);

	return engine;
}

BuildingDesc engine_current_building(Engine *engine) {
	return engine->building_descriptions[engine->selected_building];
}

void engine_destroy(Engine *engine) {
	buildings_unload(engine->building_descriptions, BUILDING_KIND_COUNT);
	free(engine->building_descriptions);
	darray_free(engine->building_instances);
	darray_free(engine->persons);
}
