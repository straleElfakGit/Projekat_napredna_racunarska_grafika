#ifndef APPLICATION_H
#define APPLICATION_H

#include "ApplicationBase.h"

class Application : public ApplicationBase
{
private:
	void InitializeImGui();

protected:
	virtual void Loop() override;
	virtual void Initialize() override;

public:
	Application();
	~Application();
};

#endif //! APPLICATION_H