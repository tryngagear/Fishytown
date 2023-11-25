#ifndef CORE_GEOMETRY_PRIMITIVES_H
#define CORE_GEOMETRY_PRIMITIVES_H

namespace Settlement
{
	namespace Geometry
	{
		static const float quad_vertices[] = {
			-0.5f,	-0.5f,	0.0f	,
			0.5f,	-0.5f,	0.0f	,
			0.5f,	0.5f,	0.0f	,
			-0.5f,	0.5f,	0.0f	
		};

		static const float cube_vertices[] = {
			-0.5f,	-0.5f,	-0.5f	,
			0.5f,	-0.5f,	-0.5f	,
			0.5f,	0.5f,	-0.5f	,
			-0.5f,	0.5f,	-0.5f	,
			-0.5f,	-0.5f,	0.5f	,
			0.5f,	-0.5f,	0.5f	,
			0.5f,	0.5f,	0.5f	,
			-0.5f,	0.5f,	0.5f	
		};
	}
}

#endif // !CORE_GEOMETRY_PRIMITIVES_H
