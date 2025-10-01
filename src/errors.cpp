#pragma once

#include<bits/stdc++.h>

namespace errors {
	void fatal_error(const std::string &message) {
	    std::cerr << message << std::endl;
	    std::exit(1);
	}
}
