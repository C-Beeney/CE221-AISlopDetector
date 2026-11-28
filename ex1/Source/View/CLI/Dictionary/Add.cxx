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

#include <View/CLI/Dictionary/Add.hxx>
#include <Application/Application.hxx>
#include <Model/SlopDictionary.hxx>

#include <iostream>

#include "Dictionary.ReadCLI.hxx"

using Add = ::View::Dictionary::Add;
using SubmitEvent = ::View::View::SubmitEvent;

void
Add::display(
	SubmitEvent &submitEvent
) const {

	::std::string user_entry = readEntry();

	using SlopDictionary = ::Model::SlopDictionary;
	using App = ::Application::Application;

	using Mut = ::Model::Model::mut;

	/* Just a fun note: I captured &user_entry initially. The string
	 * was reclaimed before the event was processed, leading to
	 * gibberish being written to disk.
	 */
	submitEvent( [user_entry](App &a)
	{ 
		auto &dict = a.getPropertyByName
			<SlopDictionary, Mut::mut_true>
				("slopDictionary");

		auto e = dict.add(user_entry);

		if (SlopDictionary::Error::OK != e)
			::std::cout
				<< "Operation failed : "
				<< dict.ErrorString[(int)e]
				<< std::endl;
		
		a.setCurrentViewByName("landing");
	});

}