#pragma once

namespace GameSmith {
	// A base class for all render components that need to be aware of when they are destroyed. This is used to prevent destruction of critical rendering resources while they are still in use.
	class DestroySensitive
	{
	public:
		DestroySensitive() = default;
		DestroySensitive(const DestroySensitive&) = default;
		virtual ~DestroySensitive() = default;

		// Call when the object is being used
		virtual void Use() = 0;
		virtual void Release() = 0;
	};
};