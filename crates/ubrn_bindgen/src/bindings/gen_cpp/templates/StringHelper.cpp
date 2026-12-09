{%- import "macros.cpp" as cpp %}
{%- let ns = ci.cpp_namespace() %}

// Utility functions for serialization/deserialization of strings.
{% let func = ci.ffi_function_string_to_bytelength() %}
{%- call cpp::cpp_fn_from_js_decl(func) %} {
    try {
        auto string = args[0].asString(rt).utf8(rt);
        auto len = string.size();
        {{ ns }}::OwnedBuffer::clear(string.data(), len);
        return jsi::Value(rt, static_cast<double>(len));
    } catch (const std::logic_error &e) {
        throw jsi::JSError(rt, e.what());
    }
}

{% let func = ci.ffi_function_string_to_arraybuffer() %}
{%- call cpp::cpp_fn_from_js_decl(func) %} {
    try {
        auto string = args[0].asString(rt).utf8(rt);
        auto len = string.size();
        auto payload = std::make_shared<{{ ns }}::OwnedBuffer>(len);
        if (len > 0) {
            std::memcpy(payload->data(), string.data(), len);
        }
        {{ ns }}::OwnedBuffer::clear(string.data(), len);

        auto arrayBuffer = jsi::ArrayBuffer(rt, payload);
        return {{ ci.cpp_namespace_includes() }}::Bridging<jsi::ArrayBuffer>::arraybuffer_to_value(rt, arrayBuffer);
    } catch (const std::logic_error &e) {
        throw jsi::JSError(rt, e.what());
    }
}

{% let func = ci.ffi_function_arraybuffer_to_string() %}
{%- call cpp::cpp_fn_from_js_decl(func) %} {
    return {{ ci.cpp_namespace_includes() }}::Bridging<std::string>::arraybuffer_to_string(rt, args[0]);
}
