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

#pragma once

#include <Model/Model.hxx>

template<typename T, ::Model::Model::mut M = ::Model::Model::mut::mut_false>
	requires (M == ::Model::Model::mut::mut_false)
T const &
::Model::Model::getPropertyByName(
	::std::string_view const name
) const {
	return ::std::any_cast<::std::reference_wrapper<T>>
			(this->prop.at(name)).get();
}

template<typename T, ::Model::Model::mut M = ::Model::Model::mut::mut_true>
	requires (M == ::Model::Model::mut::mut_true)
T &
::Model::Model::getPropertyByName(
	::std::string_view const name
) {
	return ::std::any_cast<::std::reference_wrapper<T>>
			(this->prop.at(name)).get();
}

/* This function has basically no reason to exist. */
template<typename T>
T &
::Model::Model::operator[](
	::std::string_view const name
) {
	return ::std::any_cast<::std::reference_wrapper<T>>
			(this->prop.at(name)).get();
}