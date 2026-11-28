/*---------------------------------------------------------------------------\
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
\---------------------------------------------------------------------------*/

#include "Model/SlopDictionary.hxx"
#include <cassert>

#include <new>

#include <Application/AISlopDetector.hxx>

#include <Util/ScanByID.hxx>

int
main(
	int    argc [[maybe_unused]]  ,
	char * argv [[maybe_unused]][],
	char * envp [[maybe_unused]][]
) {
	using ::std::nothrow;
	using namespace ::Application;
	using namespace ::Model;

	auto dict = new (nothrow) SlopDictionary(
			SlopDictionary::Mode::SYNC,
			"shared/slop_dictionary.txt"
	);
	assert(dict and "SlopDictionary was successfully allocated.");

	auto app = new (nothrow) AISlopDetector(dict);
	assert(app and "Application was successfully allocated.");
	app->run();

	delete app;
}