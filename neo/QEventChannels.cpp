#include "QEventChannels.hpp"

namespace neo {
	QEventChannels::QEventChannels() : qBus("main"), qLogBus("logger") {
		//qBus.runAsync();
		qLogBus.runAsync();
	}

	QEventChannels::~QEventChannels() {
		//qBus.stop();
		qLogBus.stop();
	}

}
neo::QEventChannels qc;
