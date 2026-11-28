/*---------------------------------------------------------------------------|
|                                                                            |
|   Copyright 2026 Connor R Beeney                                           |
|                                                                            |
|   Licensed under the Apache License, Version 2.0 (the "License");          |
|   you may not use this file except in compliance with the License.         |
|   You may obtain a copy of the License at                                  |
|                                                                            |
|       http://www.apache.org/licenses/LICENSE-2.0                           |
|                                                                            |
|   Unless required by applicable law or agreed to in writing, software      |
|   distributed under the License is distributed on an "AS IS" BASIS,        |
|   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. |
|   See the License for the specific language governing permissions and      |
|   limitations under the License.                                           |
|                                                                            |
|---------------------------------------------------------------------------*/

#pragma once

#include <Model/SlopDictionary.hxx>
#include <ostream>

#ifdef _
	#error NONONOGODPLEASENO...NO!
#endif

#define _(x) x ? x

inline ::std::ostream &operator<<(
	::std::ostream &o,
	::Model::SlopDictionary const &slopDictionary
) {
	auto const &entries = slopDictionary.getEntries();

	auto out { [&o](auto n, auto _) {
		o << "Entry("
		  << n
		  << ") -> " << _;
	}};

	if (slopDictionary.isEmpty()) {
		o << "Dictionary empty";

		goto end;
	}

	for (auto it = entries; it < slopDictionary.getEntries()
			+ slopDictionary.ENTRY_MAX - 1; ++it) {
		auto n = it - slopDictionary.getEntries() + 1;
		out(n, _(*it) : "[[EMPTY]]");
		o << "\n";
	}

	out(
		slopDictionary.ENTRY_MAX,
		_(slopDictionary[ slopDictionary.ENTRY_MAX-1]
			) : "[[EMPTY]]"
	);

end:	return o;
}

#undef _