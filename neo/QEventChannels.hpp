#pragma once
#include <Core/QEventBus.hpp>

namespace neo {
	struct QEventChannels {
		QEventChannels();
		~QEventChannels();
		core::QEventBus qBus, qLogBus;
	};
}
