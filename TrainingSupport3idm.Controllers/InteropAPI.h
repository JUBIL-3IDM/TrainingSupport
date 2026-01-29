#pragma once

#ifdef TRAININGSUPPORT3IDM_CONTROLLERS_EXPORTS
#define TRAININGSUPPORT3IDM_CONTROLLERS_API __declspec(dllexport)
#else
#define TRAININGSUPPORT3IDM_CONTROLLERS_API __declspec(dllimport)
#endif

class IManagedViewController;

extern "C" TRAININGSUPPORT3IDM_CONTROLLERS_API void Initialize();
extern "C" TRAININGSUPPORT3IDM_CONTROLLERS_API void Uninitialize();
extern "C" TRAININGSUPPORT3IDM_CONTROLLERS_API void SetupMastercamConfiguration(bool isMetric, double systemTolerance);
extern "C" TRAININGSUPPORT3IDM_CONTROLLERS_API IManagedViewController* ViewControllerFactory(const std::type_info& modelType);
