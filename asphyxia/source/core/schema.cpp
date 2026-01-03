
#include "schema.h"

#include <vector>
#include <algorithm>

#include "../core.h"

#include "interfaces.h"
#include "../sdk/interfaces/ischemasystem.h"

#include "../utilities/log.h"

struct SchemaData_t
{
	FNV1A_t uHashedFieldName = 0x0ULL;
	std::uint32_t uOffset = 0x0U;
};

static std::vector<SchemaData_t> vecSchemaData;

bool SCHEMA::Setup()
{
	CSchemaSystemTypeScope* pClientTypeScope = I::SchemaSystem->FindTypeScopeForModule("client.dll");
	if (!pClientTypeScope)
		return false;

	for (uint16_t c = 0; c < pClientTypeScope->declared_classes_num; ++c)
	{
		declared_class_entry& entry = pClientTypeScope->declared_classes[c];
		declared_class* pDeclaredClassInfo = entry.declared_classes;

		if (!pDeclaredClassInfo || !pDeclaredClassInfo->schema_class)
			continue;

		const char* class_name = pDeclaredClassInfo->schema_class->name;
		if (!class_name)
			continue;

		schema_field* fields = pDeclaredClassInfo->schema_class->fields;
		uint16_t fields_count = pDeclaredClassInfo->schema_class->fields_num;

		if (!fields)
			continue;

		for (uint16_t f = 0; f < fields_count; ++f)
		{
			const char* field_name = fields[f].name;
			if (!field_name)
				continue;

			CRT::String_t<MAX_PATH> szFieldClassBuffer("%s->%s", class_name, field_name);
			vecSchemaData.emplace_back(FNV1A::Hash(szFieldClassBuffer.Data()), fields[f].offset);
		}
	}

	return true;
}

std::uint32_t SCHEMA::GetOffset(const FNV1A_t uHashedFieldName)
{
	if (const auto it = std::ranges::find_if(vecSchemaData, [uHashedFieldName](const SchemaData_t& data) { return data.uHashedFieldName == uHashedFieldName; }); it != vecSchemaData.end())
		return it->uOffset;

	CS_ASSERT(false);
	return 0U;
}