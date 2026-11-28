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

#include "Dictionary.ReadCLI.hxx"

#include <cctype>
#include <iostream>

#include <ranges>

static inline const ::std::string
readUserInput( ::std::string_view const prompt
) {
	::std::cout << prompt << ::std::flush;
	::std::string input;
	::std::getline(::std::cin, input);

	using ::std::views::transform;
	auto const ret = input | transform([] (char c)
			{	return (char) std::toupper(c);
			});

	auto const out = ::std::string(ret.begin(), ret.end());

	return out;
}

unsigned
readIndex( void
) {
	auto const out = (unsigned)
			::std::stoul(readUserInput("Index : ")) - 1;

	return out;
}

::std::string
readEntry( void
) {
	auto const out = readUserInput("Entry : ");

	return out;
}