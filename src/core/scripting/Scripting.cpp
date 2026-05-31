#include "Scripting.h"

#ifdef _WIN32
    void *Quark::ScriptsManager::load_library(const char_t *path)
    {
        HMODULE h = ::LoadLibraryW(path);
        assert(h != nullptr);
        return (void*)h;
    }
    void *Quark::ScriptsManager::get_export(void *h, const char *name)
    {
        void *f = reinterpret_cast<void*>(::GetProcAddress((HMODULE)h, name));
        assert(f != nullptr);
        return f;
    }
#else
    void *Quark::ScriptsManager::load_library(const char_t *path)
    {
        void *h = dlopen(path, RTLD_LAZY | RTLD_LOCAL);
        assert(h != nullptr);
        return h;
    }
    void *Quark::ScriptsManager::get_export(void *h, const char *name)
    {
        void *f = dlsym(h, name);
        assert(f != nullptr);
        return f;
    }
#endif

    // <SnippetLoadHostFxr>
    // Using the nethost library, discover the location of hostfxr and get exports
    bool Quark::ScriptsManager::load_hostfxr(const char_t *assembly_path)
    {
        get_hostfxr_parameters params { sizeof(get_hostfxr_parameters), assembly_path, nullptr };
        // Pre-allocate a large buffer for the path to hostfxr
        char_t buffer[MAX_PATH];
        size_t buffer_size = sizeof(buffer) / sizeof(char_t);
        int rc = get_hostfxr_path(buffer, &buffer_size, &params);
        if (rc != 0)
            return false;

        // Load hostfxr and get desired exports
        // NOTE: The .NET Runtime does not support unloading any of its native libraries. Running
        // dlclose/FreeLibrary on any .NET libraries produces undefined behavior.
        void *lib = load_library(buffer);
        init_for_cmd_line_fptr = (hostfxr_initialize_for_dotnet_command_line_fn)get_export(lib, "hostfxr_initialize_for_dotnet_command_line");
        init_for_config_fptr = (hostfxr_initialize_for_runtime_config_fn)get_export(lib, "hostfxr_initialize_for_runtime_config");
        get_delegate_fptr = (hostfxr_get_runtime_delegate_fn)get_export(lib, "hostfxr_get_runtime_delegate");
        run_app_fptr = (hostfxr_run_app_fn)get_export(lib, "hostfxr_run_app");
        close_fptr = (hostfxr_close_fn)get_export(lib, "hostfxr_close");

        return (init_for_config_fptr && get_delegate_fptr && close_fptr);
    }
    // </SnippetLoadHostFxr>

    // <SnippetInitialize>
    // Load and initialize .NET Core and get desired function pointer for scenario
    load_assembly_and_get_function_pointer_fn Quark::ScriptsManager::get_dotnet_load_assembly(const char_t *config_path)
    {
        // Load .NET Core
        void *load_assembly_and_get_function_pointer = nullptr;
        hostfxr_handle cxt = nullptr;
        int rc = init_for_config_fptr(config_path, nullptr, &cxt);
        if (rc != 0 || cxt == nullptr)
        {
            std::cerr << "Init failed: " << std::hex << std::showbase << rc << std::endl;
            close_fptr(cxt);
            return nullptr;
        }

        // Get the load assembly function pointer
        rc = get_delegate_fptr(
            cxt,
            hdt_load_assembly_and_get_function_pointer,
            &load_assembly_and_get_function_pointer);
        if (rc != 0 || load_assembly_and_get_function_pointer == nullptr)
            std::cerr << "Get delegate failed: " << std::hex << std::showbase << rc << std::endl;

        close_fptr(cxt);
        return (load_assembly_and_get_function_pointer_fn)load_assembly_and_get_function_pointer;
    }
    // </SnippetInitialize>

    
namespace Quark{
    std::string MonoNativeField::getName(){
        return MonoNativeString::toStandartStringWithFree(Core::instance->scriptsManager->managedCallbacks.Field_GetName(*this));
    }
    uint32_t MonoNativeField::getType(){
        return Core::instance->scriptsManager->managedCallbacks.Field_GetType(*this);
    }

    void MonoNativeField::setInt32Value(void* objGcHandlePtr, int32_t value){
        Core::instance->scriptsManager->managedCallbacks.Field_SetInt32Value(objGcHandlePtr, *this, value);
    }
    int32_t MonoNativeField::getInt32Value(void* objGcHandlePtr){
        return Core::instance->scriptsManager->managedCallbacks.Field_GetInt32Value(objGcHandlePtr, *this);
    }
    void MonoNativeField::setUint32Value(void* objGcHandlePtr, uint32_t value){
        Core::instance->scriptsManager->managedCallbacks.Field_SetUint32Value(objGcHandlePtr, *this, value);
    }
    uint32_t MonoNativeField::getUint32Value(void* objGcHandlePtr){
        return Core::instance->scriptsManager->managedCallbacks.Field_GetUint32Value(objGcHandlePtr, *this);
    }
    void MonoNativeField::setBooleanValue(void* objGcHandlePtr, bool value){
        Core::instance->scriptsManager->managedCallbacks.Field_SetBooleanValue(objGcHandlePtr, *this, MonoNativeBool(value));
    }
    bool MonoNativeField::getBooleanValue(void* objGcHandlePtr){
        return MonoNativeBool::getValue(Core::instance->scriptsManager->managedCallbacks.Field_GetBooleanValue(objGcHandlePtr, *this));
    }
    void MonoNativeField::setFloatValue(void* objGcHandlePtr, float value){
        Core::instance->scriptsManager->managedCallbacks.Field_SetFloatValue(objGcHandlePtr, *this, value);
    }
    float MonoNativeField::getFloatValue(void* objGcHandlePtr){
        return Core::instance->scriptsManager->managedCallbacks.Field_GetFloatValue(objGcHandlePtr, *this);
    }
    void MonoNativeField::setStringValue(void* objGcHandlePtr, std::string value){
        auto nStr = MonoNativeString::createFromStandartString(value);
        Core::instance->scriptsManager->managedCallbacks.Field_SetStringValue(objGcHandlePtr, *this, nStr);
        MonoNativeString::_delete(nStr);
    }
    std::string MonoNativeField::getStringValue(void* objGcHandlePtr){
        return MonoNativeString::toStandartStringWithFree(Core::instance->scriptsManager->managedCallbacks.Field_GetStringValue(objGcHandlePtr, *this));
    }
}