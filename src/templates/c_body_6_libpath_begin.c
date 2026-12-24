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
GDO_INLINE bool _gdo_libpath_found(const gdo_char_t *, bool);
GDO_INLINE bool _gdo_libpath_any_method(bool);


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


GDO_INLINE bool _gdo_libpath_found(const gdo_char_t *path, bool force_abspath)
{
    if (!path || *path == 0) {
        return false;
    }

    if (!force_abspath) {
        return true;
    }

    /* check if path is absolute */

#ifdef _WIN32

    /* skip leading namespace specifier */
    if (_tcsncmp(path, _T("\\" "\\" "?" "\\"), 4) == 0 || /* "\\?\" file namespace */
        _tcsncmp(path, _T("\\" "\\" "." "\\"), 4) == 0 || /* "\\.\" device namespace */
        _tcsncmp(path, _T("\\" "?"  "?" "\\"), 4) == 0)   /* "\??\" NT namespace? */
    {
        path += 4;
    }

    /* drive letter + colon + separator, i.e. "C:\" or "z:/" */
    if (_tcsnlen(path, 3) == 3 &&
        _istalpha(*path) &&
        path[1] == _T(':') &&
        (path[2] == _T('\\') || path[2] == _T('/')))
    {
        return true;
    }

    return false;

#else

    return (*path == '/');

#endif //!_WIN32
}


#ifdef GDO_WINAPI
GDO_INLINE bool _gdo_libpath_winapi(bool force_abspath)
{
    DWORD nSize = GetModuleFileName(gdo_hndl.handle, gdo_hndl.libpath, GDO_BUFLEN);

    if (nSize > 0 && nSize < GDO_BUFLEN &&
        _gdo_libpath_found(gdo_hndl.libpath, force_abspath))
    {
        return true;
    }

    gdo_hndl.libpath[0] = 0;

    return false;
}
#endif //GDO_WINAPI




