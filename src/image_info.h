
#ifndef IMAGE_INFO_H
#define IMAGE_INFO_H

typedef struct {
	const char *path;
	int width;
	int height;
	int subdivisions;
	int node_count;
} ImageInfo;

#endif // IMAGE_INFO_H
