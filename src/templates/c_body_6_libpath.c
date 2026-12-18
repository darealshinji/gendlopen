/*****************************************************************************/
/*                        get the loaded library path                        */
/*****************************************************************************/
GDO_INLINE bool _gdo_library_path(void);

GDO_LINKAGE const gdo_char_t *gdo_library_path(void)
{
#if defined(GDO_HAVE_DLINFO) || \
    defined(GDO_HAVE_DLADDR) || \
    defined(GDO_HAVE_PROC_SELF_MAPS) || \
    defined(GDO_WINAPI) || \
    defined(GDO_DLFCN_WIN32) || \
    defined(__HAIKU__) || \
    defined(_AIX)

    _gdo_clear_error();

    if (!gdo_lib_is_loaded()) {
        _gdo_set_error_no_library_loaded();
        return NULL;
    }

    if (gdo_hndl.libpath[0] != 0 || _gdo_library_path()) {
        return gdo_hndl.libpath;
    }

#else

    _gdo_save_to_errbuf("function not implemented");

#endif

    /* error */
    return NULL;
}


#if defined(GDO_HAVE_DLINFO) || \
    defined(GDO_HAVE_DLADDR) || \
    defined(GDO_HAVE_PROC_SELF_MAPS) || \
    defined(__HAIKU__)

GDO_INLINE bool _gdo_copy_libpath(const char *path)
{
    size_t len = strlen(path);

    if (len < GDO_BUFLEN) {
        memcpy(gdo_hndl.libpath, path, len + 1);
        return true;
    }

    return false;
}

#endif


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


