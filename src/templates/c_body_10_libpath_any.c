GDO_INLINE bool _gdo_libpath_found(bool force_abspath)
{
    gdo_char_t *lp = gdo_hndl.libpath;

#ifdef _WIN32

    GDO_UNUSED(force_abspath);

    return (*lp != 0);

#else

    return (( force_abspath && *lp == '/') ||
            (!force_abspath && *lp != 0));

#endif //!_WIN32
}


GDO_INLINE void _gdo_libpath_any_method(bool force_abspath)
{
    /* dlinfo() */
    _gdo_libpath_dlinfo(force_abspath);

    if (_gdo_libpath_found(force_abspath)) {
        return;
    }

    /* library handle */
    _gdo_libpath_from_handle();

    if (_gdo_libpath_found(force_abspath)) {
        return;
    }

    /* dladdr() */
    _gdo_libpath_dladdr();

    if (_gdo_libpath_found(force_abspath)) {
        return;
    }

    /* AIX loadquery() */
    _gdo_libpath_aix();

    if (_gdo_libpath_found(force_abspath)) {
        return;
    }

    /* /proc/self/maps (absolute path only) */
    if (force_abspath) {
        _gdo_libpath_procmap();
    }
}


GDO_INLINE bool _gdo_library_path(void)
{
    /* try to get absolute library path,
     * ignoring relative path results */
    _gdo_libpath_any_method(true);

#if !defined(_WIN32)
    /* try to get relative library path */
    if (gdo_hndl.libpath[0] == 0) {
        _gdo_libpath_any_method(false);
    }
#endif

    if (gdo_hndl.libpath[0] == 0) {
        _gdo_save_to_errbuf(_T("failed to get library path"));
        return false;
    }

    _gdo_clear_error();

    return true;
}

/*****************************************************************************/




