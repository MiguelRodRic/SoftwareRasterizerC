#pragma once

typedef struct
{
	float mouseWheelZoom;
	float mouseWheelZoomStep;
	float mouseDisplacementX;
	float mouseDisplacementY;
	float mouseDisplacementStep;
	float mouseAngularDisplacementX;
	float mouseAngularDisplacementY;
	float mouseAngularDisplacementStep;
	bool mouseIsDragging;
	bool mouseAllowDragging;
	bool mouseAllowAngularDragging;
} InputState;