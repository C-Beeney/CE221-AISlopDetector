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

#include<Util/ScanByID.hxx>

#include <new>

#include <cstring>

#ifdef _WIN32
#	define strtok_r strtok_s
#endif /*_WIN32*/

::std::variant<::std::string, ::Util::ScanByIDErrorCode>
Util::scanByID(
	::std::string_view const path,
	::std::string_view const ID
) {

	using ::Util::ScanByIDErrorCode;

	FILE *fp;
	unsigned size;
	char *data;
	char *stateptr {};
	char *line;
	::std::variant<::std::string,
			::Util::ScanByIDErrorCode> rv;

	fp = ::std::fopen(path.data(), "rb");

	if (not fp)
		return IO;
	
	::std::fseek(fp, 0, SEEK_END);
	size = ftell(fp);

	::std::fseek(fp, 0, SEEK_SET);
	data = new (::std::nothrow) char[size + 1];
	if (not data) {
		::std::fclose(fp);
		return MEM;
	}

	/* THIS IS NOT SAFE IF THE READ IS STOPPED VIA INTERRUPT !!! */
	if (size != ::std::fread(data, 1, size, fp)) {
		::std::fclose(fp);
		rv = IO;
		goto cleanup;
	}
	
	::std::fclose(fp);

	for (line = ::strtok_r(data, "\n", &stateptr);
			line;
			line = ::strtok_r(nullptr, "\n", &stateptr)) {
		char *sep, *lineID, *lineEntry;

		if (not (sep = ::std::strchr(line, '|')))
			continue;
		else
			*sep = '\0';

		lineID = line, lineEntry = sep + 1;

		if (!::std::strcmp(lineID, ID.data())) {
			rv = ::std::string(lineEntry);
			goto cleanup;
		}
	}

	/* Here will only be reached if no maching ID is found. */
	rv = NOT_FOUND;

cleanup:
	delete[] data;
	return rv;
	
}