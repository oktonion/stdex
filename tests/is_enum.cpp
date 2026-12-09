#include "../stdex/include/core.h"
#include "../stdex/include/type_traits.hpp"

#include <string>

struct ClassType {};
struct ConvType 
{
    template<class T>
    operator T() { return T(); }
};
enum EnumType {};

struct ConvTypeInt
{
    ConvTypeInt(int) {}
    template<class T>
    operator T() { return T(); }
};

struct ClassType1 { ClassType1(int); };

union ConvUnionType {
    float a;
    ClassType b;
    template<class T>
    operator T() { return T(); }
    ConvUnionType(int){}
};

typedef union {
    float a;
    ClassType b;
}
UnionType;

typedef union {
    float a;
    ClassType b;
    operator int() const { return 0; }
}
ConvUnionTypeInt;

int main(void)
{
    using namespace stdex;
    
    // Positive tests.
    STATIC_ASSERT(is_enum<EnumType>::value == (true), should_be_enum);

    // Negative tests.
    STATIC_ASSERT(is_enum<void>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<int>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<float>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<int[2]>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<int*>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<int(*)(int)>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<float&>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<float(&)(float)>::value == (false), should_not_be_enum);
    typedef int(ClassType::* class_member_type);
    STATIC_ASSERT(is_enum<class_member_type>::value == (false), should_not_be_enum);
    typedef int (ClassType::* class_member_function_type) (int);
    STATIC_ASSERT(is_enum<class_member_function_type>::value == (false), should_not_be_enum);
    typedef int function_type(int);
    STATIC_ASSERT(is_enum<function_type>::value == (false), should_not_be_enum);

    STATIC_ASSERT(is_enum<ConvType>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<UnionType>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<ConvUnionType>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<ConvTypeInt>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<ClassType1>::value == (false), should_not_be_enum);

    STATIC_ASSERT(is_enum<ConvType>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<ConvUnionTypeInt>::value == (false), should_not_be_enum);

    // Sanity check.
    STATIC_ASSERT(is_enum<ClassType>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<std::string>::value == (false), should_not_be_enum);
    STATIC_ASSERT(is_enum<stdex::nullptr_t>::value == (false), should_not_be_enum);

    return 0;
}
