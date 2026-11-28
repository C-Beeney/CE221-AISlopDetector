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

#include <View/CLI/Landing.hxx>
#include <Model/SlopDictionary.hxx>

#include <Application/AISlopDetector.hxx>

#include <iostream>
#include <string>

#include <cassert>

void ::View::Landing::display(
	::View::View::SubmitEvent &submitEvent
) const {
	auto c { -1 };
	const ::std::vector<const char*> optNames {
		"add", "edit", "remove", "scan", "show"};

	std::cout
		<< "AI Slop Detector:\n"
		<< "\t" << ++c + 1 << " - Add an expression"       "\n"
		<< "\t" << ++c + 1 << " - Edit an expression"      "\n"
		<< "\t" << ++c + 1 << " - Remove an expression"    "\n"
		<< "\t" << ++c + 1 << " - Scan a text by ID"       "\n"
		<< "\t" << ++c + 1 << " - Show dictionary"         "\n"
		<< "\t" << ++c + 1 << " - Exit"                    "\n"
		<< "Option: " << std::flush;

	std::string ret;
	std::getline(std::cin, ret);
	auto reti = std::stoi(ret) - 1;
	
	if (ret == "6")
		submitEvent( [](::Application::Application &a)
		{	a.stop();
		});
	else
	if(reti < 0 || reti >= (signed) optNames.size())
		submitEvent( [](::Application::Application &a
				[[maybe_unused]])
		{	::std::cout << "invalid option"
					<< ::std::endl;
		});
	else
	submitEvent( [reti, optNames](::Application::Application &a)
	{	auto viewNames { a.getViewNames() };
		auto viewName  { optNames.at(reti) };
		if(::std::find(viewNames.cbegin(), viewNames.cend(),
				viewName) != viewNames.cend()) {
			a.setCurrentViewByName(viewName);
		}

		else assert(0 && "Option must be in optNames[]");
	});	
    
}