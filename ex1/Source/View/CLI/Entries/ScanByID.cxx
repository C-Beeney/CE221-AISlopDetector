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

#include "Application/Application.hxx"
#include "Util/StringMultiMatch.hxx"
#include <View/View.hxx>
#include <View/CLI/Entries/ScanByID.hxx>
#include <Model/SlopDictionary.hxx>

#include <Application/AISlopDetector.hxx>

#include <Util/ScanByID.hxx>
#include <Util/StringMultiMatch.hxx>

#include <algorithm>
#include <iostream>
#include <string>
#include <ranges>
#include <cassert>
#include <variant>

void
::View::Entries::ScanByID::display(
	::View::View::SubmitEvent &submitEvent
) const {

	::std::cout << "Enter text ID: " << ::std::flush;
	::std::string user_input;
	::std::getline(::std::cin, user_input);

	using ::std::views::transform;
	auto capital = user_input | transform([] (auto &c)
	{	return static_cast<char>(::std::toupper(c));
	});

	user_input = {capital.begin(), capital.end()};

	auto res = ::Util::scanByID(
		"shared/texts.txt",
		user_input);

	using App = ::Application::Application;
	using Str = ::std::string;
	auto S = submitEvent;
	if (Str *val = std::get_if<Str>(&res)
		) { Str entry {*val}; S([entry](App &a) {
		::std::cout << "Text: " << entry << std::endl;
		
		using SlopDictionary = ::Model::SlopDictionary;

		auto &e = a.getPropertyByName<SlopDictionary>
				("slopDictionary").getEntries();

		using ::std::views::filter;
		auto nv { e
			| filter([](auto p)
				{return nullptr!=p;})
			| transform([](auto p)
				{return ::std::string_view(p);}
		)};

		auto matches = ::Util::stringMultiMatch(entry,
				{nv.begin(), nv.end()});

		if (matches.size()) {
			::std::cout << "Matches: ";

			for (auto const &m : matches) {
				::std::cout << e[m] << " ";
			}

			::std::cout << ::std::endl;
		}

		else ::std::cout << "No matches" << ::std::endl;


		a.setCurrentViewByName("landing");
	}); return; }

	auto err = ::std::get<::Util::ScanByIDErrorCode>(res);

	if (::Util::ScanByIDErrorCode::NOT_FOUND == err)
		::std::cerr << "ID not found" << ::std::endl;
	else ::std::cerr
		<< "Unable to locate '" << user_input
		<< "' in database.\n\tError: "
		<< ::Util::scanByIDErrorCodeAsString[
			::std::get<::Util::ScanByIDErrorCode>(
				res)]
		<< ::std::endl;
	
	submitEvent([user_input] (
		::Application::Application &a
	) {
		a.setCurrentViewByName("landing");
	});

}