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

#include <View/CLI/Dictionary/Edit.hxx>

#include <Model/SlopDictionary.hxx>
#include <Application/Application.hxx>

#include "Dictionary.ReadCLI.hxx"

#include <iostream>
#include <string>

using Edit = ::View::Dictionary::Edit;
using SubmitEvent = ::View::View::SubmitEvent;

void
Edit::display(
	SubmitEvent &submitEvent
) const {

	using SlopDictionary = ::Model::SlopDictionary;
	using App = ::Application::Application;

	using Mut = ::Model::Model::mut;
	
	auto const index      = readIndex();
	auto const user_entry = readEntry();

	using SlopDictionary = ::Model::SlopDictionary;
	using App = ::Application::Application;

	using Mut = ::Model::Model::mut;

	submitEvent( [user_entry, index](App &a)
	{ 
		auto &dict = a.getPropertyByName
			<SlopDictionary, Mut::mut_true>
				("slopDictionary");

		auto e = dict.replace(user_entry, index);

		if (SlopDictionary::Error::OK != e)
			::std::cout
				<< "Operation failed : "
				<< dict.ErrorString[e]
				<< std::endl;
		
		a.setCurrentViewByName("landing");
	});
}