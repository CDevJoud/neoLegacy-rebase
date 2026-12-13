#pragma once

namespace neo::core {

	class PrivateData {
	public:
        enum UUID : uint64_t {
            NEO_CORE_VIEW_CONTEXT,              // Core rendering view context

            NEO_CORE_PLACE_HOLDER_OPAQUE,       // Data whose internal meaning is hidden
            NEO_CORE_PLACE_HOLDER_CUSTOM,       // Custom application-defined data
            NEO_CORE_PLACE_HOLDER_RESERVED,     // Reserved for future engine use
            NEO_CORE_PLACE_HOLDER_USER_DATA,    // User-defined or user-owned data
            NEO_CORE_PLACE_HOLDER_EXTENDED,     // Data added through engine extensions
            NEO_CORE_PLACE_HOLDER_GENERIC,      // General-purpose data without a specific category
            NEO_CORE_PLACE_HOLDER_UNKNOWN,      // Data whose purpose or type is unknown
        };

		virtual bool setPrivateData(const UUID& uuid, const uintptr_t& data) = 0;
		virtual bool getPrivateData(const UUID& uuid, uintptr_t& data) const = 0;
	};
}