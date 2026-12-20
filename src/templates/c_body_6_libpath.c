/*****************************************************************************/
/*                        get the loaded library path                        */
/*****************************************************************************/
#if !defined(GDO_HAVE_LIBRARY_PATH)

GDO_LINKAGE const gdo_char_t *gdo_library_path(void)
{
    _gdo_save_to_errbuf("function not implemented");
    return NULL;
}

#else //GDO_HAVE_LIBRARY_PATH

GDO_INLINE bool _gdo_copy_libpath(const char *path);
GDO_INLINE void _gdo_libpath_any_method(bool);


GDO_LINKAGE const gdo_char_t *gdo_library_path(void)
{
    /* function may be unused */
    GDO_UNUSED(_gdo_copy_libpath);

    _gdo_clear_error();

    if (!gdo_lib_is_loaded()) {
        _gdo_set_error_no_library_loaded();
        return NULL;
    }

    /* return if library path was already saved */
    if (gdo_hndl.libpath[0] != 0) {
        return gdo_hndl.libpath;
    }

    /* first try to get absolute library path
     * and ignore relative path results */
    _gdo_libpath_any_method(true);

#if !defined(_WIN32)
    /* try to get relative library path */
    if (gdo_hndl.libpath[0] == 0) {
        _gdo_libpath_any_method(false);
    }
#endif

    if (gdo_hndl.libpath[0] == 0) {
        _gdo_save_to_errbuf(_T("failed to get library path"));
        return NULL;
    }

    _gdo_clear_error();

    return gdo_hndl.libpath;
}


GDO_INLINE bool _gdo_copy_libpath(const char *path)
{
    size_t len = strlen(path);

    if (len < GDO_BUFLEN) {
        memcpy(gdo_hndl.libpath, path, len + 1);
        return true;
    }

    return false;
}


/* receive libary path directly from the handle returned by dlopen() */
GDO_INLINE void _gdo_libpath_from_handle(void)
{
#ifdef GDO_WINAPI

    /* use GetModuleFileName() to get the path */
    DWORD nSize = GetModuleFileName(gdo_hndl.handle, gdo_hndl.libpath, GDO_BUFLEN);

    if (nSize > 0 && nSize < GDO_BUFLEN) {
        return;
    }

#elif defined(GDO_DLFCN_WIN32)

    /* dlfcn-win32:
     * The handle returned by dlopen() is a `HMODULE' casted to `void *',
     * so we can directly use GetModuleFileNameA() to receive the DLL path. */

    DWORD nSize = GetModuleFileNameA((HMODULE)gdo_hndl.handle, gdo_hndl.libpath, GDO_BUFLEN);

    if (nSize > 0 && nSize < GDO_BUFLEN) {
        return;
    }

#elif defined(__HAIKU__)

    size_t len;
    const char *path = (const char *)gdo_hndl.handle;

    /* Haiku:
     * The handle returned by dlopen() is a pointer to a private `struct image_t' whose
     * first entry is a buffer of type `char[1024]' holding the full library path.
     * Although the struct is private its first entry has consistently been a char buffer.
     * For some extra safety we check the string first.
     * See `headers/private/runtime_loader/runtime_loader.h' from the Haiku sources. */

    if (path && *path == '/' &&
        (len = strnlen(path, 1024)) < 1024 &&
        path[len - 1] != '/' &&
        _gdo_copy_libpath(path))
    {
        return;
    }

#endif //!GDO_DLFCN_WIN32

    gdo_hndl.libpath[0] = 0;
}


