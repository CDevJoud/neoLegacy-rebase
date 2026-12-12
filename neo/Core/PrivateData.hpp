#pragma once

namespace neo::core {

	class PrivateData {
	public:
		enum UUID {
			NEO_CORE_VIEW_CONTEXT
		};

		virtual void setPrivateData(const UUID& uuid, const uintptr_t& data) = 0;
		virtual void getPrivateData(const UUID& uuid, uintptr_t& data) const = 0;
	};
}