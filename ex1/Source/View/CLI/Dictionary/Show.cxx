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

#include <View/CLI/Dictionary/Show.hxx>
#include <Model/SlopDictionary.hxx>
#include <Application/Application.hxx>

#include <functional>
#include <iostream>

using Show = ::View::Dictionary::Show;
using SubmitEvent = ::View::View::SubmitEvent;

void
Show::display(
	SubmitEvent &submitEvent
) const {

	using SlopDictionary = ::Model::SlopDictionary;
	using App = ::Application::Application;

	submitEvent( [](App &a)
	{
		SlopDictionary const &dict {
			a.getPropertyByName<SlopDictionary>
				("slopDictionary")
		};

		::std::cout << dict << ::std::endl;

		a.setCurrentViewByName("landing");
	});

}