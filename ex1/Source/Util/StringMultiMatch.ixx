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

#include <Util/StringMultiMatch.hxx>

#include <vector>
#include <string_view>
#include <algorithm>
#include <functional>
#include <string>

inline ::std::vector<unsigned>
Util::stringMultiMatch(
	::std::string_view haystack,
	::std::vector<::std::string_view> needles
) {
	::std::string upperHaystack(haystack);

	::std::vector<unsigned> out;

	::std::transform(
		haystack.cbegin(),
		haystack.cend(),
		upperHaystack.begin(),
		[] (auto c) {
			return ::std::toupper(c);
	}	);

	for (auto const &needle : needles) {
		if (auto const &it = ::std::search(
			upperHaystack.cbegin(),
			upperHaystack.cend(),
			::std::boyer_moore_searcher(
				needle.begin(),
				needle.end())
		); it != upperHaystack.cend())
			out.emplace_back( ::std::distance(
				needles.cbegin(), ::std::find(
					needles.cbegin(),
					needles.cend(),
					needle
			))	);
	}

	return out;
}
