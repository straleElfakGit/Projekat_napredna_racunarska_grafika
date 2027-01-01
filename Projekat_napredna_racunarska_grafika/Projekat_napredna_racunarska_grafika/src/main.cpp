#include "Logging/Logger.h"
#include "Application/Application.h"
#include "Scene/SceneMenu.h"
#include "Phases/Phase0/ScenePhase0.h"
#include "Phases/Phase1/ScenePhase1.h"

int main()
{
    Logger::Init();
    
    LOG_FUNC();
    LOG_INFO("Startujem program");

    Application app;

    SceneMenu* menu = new SceneMenu(&app);

    menu->RegisterScene<ScenePhase0>("Phase0", &app);
    menu->RegisterScene<ScenePhase1>("Phase1", &app);

    app.SetMenuScene(menu);
    app.Run();

	return 0;
}