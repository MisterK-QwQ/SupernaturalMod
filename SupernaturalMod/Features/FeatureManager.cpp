#include "FeatureManager.hpp"

void FeatureManager::init(){
	LOGF(INFO, "initializing FeatureManager.");

	LOGF(INFO, "initializing event dispatcher.");
	mDispatcher = std::make_unique<nes::event_dispatcher>();
	LOGF(INFO, "Successfully created event dispatcher");

	LOGF(INFO,"initializing ModuleManager");
	mModuleManager = std::make_shared<ModuleManager>();
	mModuleManager->init();
	LOGF(INFO,"Successfully initialized {} modules" , std::to_string(mModuleManager->mModules.size()));


}
void FeatureManager::shutdown(){
	LOGF(INFO, "shutting down FeatureManager.");

	LOGF(INFO,"shutting down ModuleManager");
	mModuleManager->shutdown();

	LOGF(INFO, "shutting down event dispatcher.");
	mDispatcher.reset();
}