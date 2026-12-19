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
    /* library handle */
    _gdo_libpath_from_handle();

    if (_gdo_libpath_found(force_abspath)) {
        return;
    }

    /* dlinfo() */
    _gdo_libpath_dlinfo(force_abspath);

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

#endif //GDO_HAVE_LIBRARY_PATH

/*****************************************************************************/




