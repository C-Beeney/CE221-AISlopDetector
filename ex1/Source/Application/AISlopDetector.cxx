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

#include "Model/SlopDictionary.hxx"
#include <Application/AISlopDetector.hxx>

::Application::AISlopDetector::AISlopDetector( ::Model::SlopDictionary *dict
) :	slopDictionary(*dict),
	landingView  (::std::ref(*this)),
	addView      (::std::ref(*this)),
	editView     (::std::ref(*this)),
	removeView   (::std::ref(*this)),
	showView     (::std::ref(*this)),
	scanByIDView (::std::ref(*this))
{
	this->currentView = landingView;

	viewByName = {
		{editView     .getViewName(), ::std::ref(editView    )},
		{addView      .getViewName(), ::std::ref(addView     )},
		{showView     .getViewName(), ::std::ref(showView    )},
		{removeView   .getViewName(), ::std::ref(removeView  )},
		{landingView  .getViewName(), ::std::ref(landingView )},
		{scanByIDView .getViewName(), ::std::ref(scanByIDView)}
	};

	prop = {
		{"currentView"   , std::ref(this->currentView   )},
		{"slopDictionary", std::ref(this->slopDictionary)},
	};
}

void
::Application::AISlopDetector::start( void
) {
}

void
::Application::AISlopDetector::update( void
) {	
	::View::View::SubmitEvent callable = [this](Event e)
	{	submitEvent(e);
	};

	this->currentView->get().display(callable);
	while(events.size()) {
		auto const &ev { ::std::move(events.front()) };
		ev(*this);
		events.pop();
	}
}
