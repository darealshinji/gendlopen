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

GDO_INLINE bool _gdo_copy_libpath(const char *);
GDO_INLINE bool _gdo_libpath_found(bool);
GDO_INLINE bool _gdo_libpath_any_method(bool);


GDO_LINKAGE const gdo_char_t *gdo_library_path(void)
{
    /* these functions may be unused */
    GDO_UNUSED(_gdo_copy_libpath);
    GDO_UNUSED(_gdo_libpath_found);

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
    if (!_gdo_libpath_any_method(true)) {
        /* try to get relative library path */
        _gdo_libpath_any_method(false);
    }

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


GDO_INLINE bool _gdo_libpath_found(bool force_abspath)
{
    if (!force_abspath) {
        return gdo_hndl.libpath[0] != 0;
    }

    /* check if path is absolute */

#ifdef _WIN32

    gdo_char_t *p = gdo_hndl.libpath;

    /* skip leading namespace specifier */
    if (_tcsncmp(p, _T("\\" "\\" "?" "\\"), 4) == 0 || /* "\\?\" file namespace */
        _tcsncmp(p, _T("\\" "\\" "." "\\"), 4) == 0 || /* "\\.\" device namespace */
        _tcsncmp(p, _T("\\" "?"  "?" "\\"), 4) == 0)   /* "\??\" NT namespace? */
    {
        p += 4;
    }

    /* drive letter + colon + separator, i.e. "C:\" or "z:/" */
    if (_tcsnlen(p, 3) == 3 &&
        _istalpha(p[0]) &&
        p[1] == _T(':') &&
        (p[2] == _T('\\') || p[2] == _T('/')))
    {
        return true;
    }

    return false;

#else

    return gdo_hndl.libpath[0] == '/';

#endif //!_WIN32
}


#ifdef _WIN32
GDO_INLINE bool _gdo_libpath_win32_handle(bool force_abspath)
{
#ifdef GDO_WINAPI

    DWORD nSize = GetModuleFileName(gdo_hndl.handle, gdo_hndl.libpath, GDO_BUFLEN);

#elif defined(GDO_DLFCN_WIN32)

    /* dlfcn-win32:
     * The handle returned by dlopen() is a `HMODULE' casted to `void *',
     * so we can directly use GetModuleFileNameA() to receive the DLL path. */
    DWORD nSize = GetModuleFileNameA((HMODULE)gdo_hndl.handle, gdo_hndl.libpath, GDO_BUFLEN);

#endif //!GDO_DLFCN_WIN32

    if (nSize > 0 && nSize < GDO_BUFLEN &&
        _gdo_libpath_found(force_abspath))
    {
        return true;
    }

    gdo_hndl.libpath[0] = 0;

    return false;
}
#endif //_WIN32


#ifdef __HAIKU__
GDO_INLINE bool _gdo_libpath_haiku_hack(bool force_abspath)
{
# if !defined(GDO_HAVE_DLINFO)

    size_t len;
    const char *path = (const char *)gdo_hndl.handle;

    /* The handle returned by dlopen() is a pointer to a private `struct image_t' whose
     * first entry is a buffer of type `char[1024]' holding the full library path.
     * Although the struct is private its first entry has consistently been a char buffer.
     * For some extra safety we check the string first.
     * See `headers/private/runtime_loader/runtime_loader.h' from the Haiku sources. */

    if (path && *path == '/' &&
        (len = strnlen(path, 1024)) < 1024 &&
        path[len - 1] != '/' &&
        _gdo_copy_libpath(path))
    {
        return true;
    }

# endif //!GDO_HAVE_DLINFO

    /* always absolute path */
    GDO_UNUSED(force_abspath);

    gdo_hndl.libpath[0] = 0;

    return false;
}
#endif //__HAIKU__


#ifdef __OpenBSD__
GDO_INLINE bool _gdo_libpath_openbsd_hack(bool force_abspath)
{
# if !defined(GDO_HAVE_DLINFO)

    /* Like many implementations of dlopen() the returned handle is a pointer to
     * a struct whose first entries are compatible with `struct link_map *'.
     * Although the struct is private this has consistently been the case so far.  */

    struct link_map *lm = (struct link_map *)gdo_hndl.handle;

    if (lm->l_name &&
        lm->l_name[0] == '/' &&
        _gdo_copy_libpath(lm->l_name))
    {
        return true;
    }

# endif //!GDO_HAVE_DLINFO

    /* always absolute path */
    GDO_UNUSED(force_abspath);
    gdo_hndl.libpath[0] = 0;

    return false;
}
#endif //__OpenBSD__


