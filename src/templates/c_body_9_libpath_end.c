#ifdef GDO_HAVE_DLINFO
GDO_INLINE bool _gdo_libpath_dlinfo(bool force_abspath)
{
    struct link_map *lm = NULL;

    if (dlinfo(gdo_hndl.handle, RTLD_DI_LINKMAP, &lm) == 0 &&
        lm->l_name && lm->l_name[0] != 0)
    {
# ifdef GDO_HAVE_PROC_SELF_MAPS
        /* try to get the absolute library path from /proc/self/maps */
        if (force_abspath &&
            lm->l_name[0] != '/' &&
            lm->l_addr != 0 &&
            _gdo_abspath_procmap(lm->l_addr) &&
            _gdo_libpath_found(force_abspath))
        {
            return true;
        }
# endif

        if (_gdo_copy_libpath(lm->l_name) &&
            _gdo_libpath_found(force_abspath))
        {
            return true;
        }
    }

    return false;
}
#endif //!GDO_HAVE_DLINFO


#ifdef GDO_HAVE_DLADDR
GDO_INLINE bool _gdo_call_dladdr(const void *addr, bool force_abspath)
{
    Dl_info info;

    if (addr && dladdr(addr, &info) != 0 &&
        info.dli_fname &&
        info.dli_fname[0] != 0 &&
        _gdo_copy_libpath(info.dli_fname) &&
        _gdo_libpath_found(force_abspath))
    {
        return true;
    }

    return false;
}

GDO_INLINE bool _gdo_libpath_dladdr(bool force_abspath)
{
    if (gdo_any_symbol_loaded()) {
        if (false
            || _gdo_call_dladdr((void *)GDO_RAWPTR_%%symbol%%, force_abspath)
        ) {
            return true;
        }
    }

    return false;
}
#endif //GDO_HAVE_DLADDR


GDO_INLINE bool _gdo_libpath_any_method(bool force_abspath)
{
    /* first try GetModuleFileName() on Windows */
#ifdef _WIN32
    if (_gdo_libpath_win32_handle(force_abspath)) {
        return true;
    }
#endif

    /* dlfcn */
#ifdef GDO_HAVE_DLINFO
    if (_gdo_libpath_dlinfo(force_abspath)) {
        return true;
    }
#endif
#ifdef GDO_HAVE_DLADDR
    if (_gdo_libpath_dladdr(force_abspath)) {
        return true;
    }
#endif

    /* OS specific */
#ifdef _AIX
    if (_gdo_libpath_aix(force_abspath)) {
        return true;
    }
#elif defined(__HAIKU__)
    if (_gdo_libpath_haiku_hack(force_abspath)) {
        return true;
    }
#elif defined(__OpenBSD__)
    if (_gdo_libpath_openbsd_hack(force_abspath)) {
        return true;
    }
#endif

    /* Linux, potentially others too */
#ifdef GDO_HAVE_PROC_SELF_MAPS
    if (_gdo_libpath_procmap(force_abspath)) {
        return true;
    }
#endif

    gdo_hndl.libpath[0] = 0;

    return false;
}

#endif //GDO_HAVE_LIBRARY_PATH

/*****************************************************************************/




