/*
 * Minimal clean-room OpenHarmony / Node-API (N-API) header stub for CI syntax & contract verification.
 * Defines solely the public N-API types, macros, and function prototypes referenced by
 * `adapters/harmonyos_napi/neuralime_ohos_napi.cpp` so CI compiles without external OHOS SDK downloads.
 * License: CC0-1.0 / Public Domain Interface Stub.
 */
#ifndef CI_STUBS_NAPI_NATIVE_API_H_
#define CI_STUBS_NAPI_NATIVE_API_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
  #define EXTERN_C_START extern "C" {
  #define EXTERN_C_END }
  #define NAPI_AUTO_LENGTH static_cast<size_t>(-1)
#else
  #define EXTERN_C_START
  #define EXTERN_C_END
  #define NAPI_AUTO_LENGTH ((size_t)-1)
#endif

EXTERN_C_START

typedef struct napi_env__* napi_env;
typedef struct napi_value__* napi_value;
typedef struct napi_callback_info__* napi_callback_info;

typedef napi_value (*napi_callback)(napi_env env, napi_callback_info info);
typedef napi_value (*napi_addon_register_func)(napi_env env, napi_value exports);

typedef enum {
    napi_ok = 0,
    napi_invalid_arg = 1,
    napi_generic_failure = 2
} napi_status;

typedef enum {
    napi_default = 0,
    napi_writable = 1 << 0,
    napi_enumerable = 1 << 1,
    napi_configurable = 1 << 2
} napi_property_attributes;

typedef struct {
    const char* utf8name;
    napi_value name;
    napi_callback method;
    napi_callback getter;
    napi_callback setter;
    napi_value value;
    napi_property_attributes attributes;
    void* data;
} napi_property_descriptor;

typedef struct napi_module {
    int nm_version;
    unsigned int nm_flags;
    const char* nm_filename;
    napi_addon_register_func nm_register_func;
    const char* nm_modname;
    void* nm_priv;
    void* reserved[4];
} napi_module;

napi_status napi_get_cb_info(
    napi_env env,
    napi_callback_info cbinfo,
    size_t* argc,
    napi_value* argv,
    napi_value* this_arg,
    void** data
);

napi_status napi_create_object(napi_env env, napi_value* result);
napi_status napi_get_boolean(napi_env env, bool value, napi_value* result);
napi_status napi_create_double(napi_env env, double value, napi_value* result);
napi_status napi_create_string_utf8(napi_env env, const char* str, size_t length, napi_value* result);
napi_status napi_get_value_string_utf8(napi_env env, napi_value value, char* buf, size_t bufsize, size_t* result);
napi_status napi_get_value_int32(napi_env env, napi_value value, int32_t* result);

napi_status napi_create_array_with_length(napi_env env, size_t length, napi_value* result);
napi_status napi_get_array_length(napi_env env, napi_value value, uint32_t* result);
napi_status napi_get_element(napi_env env, napi_value object, uint32_t index, napi_value* result);
napi_status napi_set_element(napi_env env, napi_value object, uint32_t index, napi_value value);

napi_status napi_set_named_property(napi_env env, napi_value object, const char* utf8name, napi_value value);
napi_status napi_define_properties(
    napi_env env,
    napi_value object,
    size_t property_count,
    const napi_property_descriptor* properties
);

void napi_module_register(napi_module* mod);

EXTERN_C_END

#endif /* CI_STUBS_NAPI_NATIVE_API_H_ */
