
#ifndef Slang_Extensions_Apache_Pre_h
#define Slang_Extensions_Apache_Pre_h


// Library includes
#include <iostream>

// Project includes
#include "Defines.h"

// Forward declarations

// Namespace declarations
using namespace Slang;


#define APACHEEXT_VARPREFIX '$'

namespace Apache {


class Pre : public Extensions::ExtensionMethod
{
public:
	Pre()
	: ExtensionMethod(nullptr, "pre", Designtime::VoidType::TYPENAME)
	{
		ParameterList params;
		params.push_back(Parameter::CreateDesigntime("text", Designtime::StringType::TYPENAME));

		setSignature(params);
	}

public:
	Runtime::ControlFlow::E execute( const ParameterList& params, Runtime::Object* /*result*/ )
	{
		ParameterList list = mergeParameters(params);

		ParameterList::const_iterator it = list.begin();

		auto param_text = (*it++).value().toStdString();

		size_t start = 0;

		while ( (start = param_text.find_first_of(APACHEEXT_VARPREFIX, start)) != std::string::npos ) {
			auto end = param_text.find_first_of(APACHEEXT_VARPREFIX, start + 1);

			if ( end == std::string::npos ) {
				break;
			}

			auto var = param_text.substr(start + 1, end - start - 1);

			Symbol* symbol = this->resolve(var, false);
			if ( !symbol ) {
				start = end;
				continue;	// skip not-existing symbols
			}
			if ( symbol->getSymbolType() != Symbol::IType::ObjectSymbol ) {
				start = end;
				continue;	// skip symbols with wrong type
			}

			auto* tmp = dynamic_cast<Runtime::Object*>(symbol);

			auto value = tmp->getValue().toStdString();

			param_text.replace(start, end - start + 1, value);

			// don't look for variables inside of the inserted value
			start += value.size();
		}

		std::cout << param_text << std::endl;

		return Runtime::ControlFlow::Normal;
	}
};


}


#endif
