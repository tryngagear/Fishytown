
// Versioning
#define SETTLEMENT_VERSION_MAJOR 0
#define SETTLEMENT_VERSION_MINOR 1
#define SETTLEMENT_VERSION_PATCH 0

// Platform
#define SETTLEMENT_DEBUG 0
#ifdef _DEBUG
	#define SETTLEMENT_DEBUG 1
#endif

// Logging
#define SDL_ASSERT_LEVEL 0

#ifdef SETTLEMENT_DEBUG
	#define SDL_ASSERT_LEVEL 2
#endif

// Clock
#define SETTLEMENT_TARGET_FPS 60

