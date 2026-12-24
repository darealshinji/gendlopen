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
            _gdo_abspath_procmap(lm->l_addr))
        {
            return true;
        }
# endif

        if (_gdo_libpath_found(lm->l_name, force_abspath)) {
            return _gdo_copy_libpath(lm->l_name);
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
        _gdo_libpath_found(info.dli_fname, force_abspath))
    {
        return _gdo_copy_libpath(info.dli_fname);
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
    /* For security and maintainance reason use only public API
     * and don't peek into the returned structs! */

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
#ifdef GDO_WINAPI
    if (_gdo_libpath_winapi(force_abspath)) {
        return true;
    }
#elif defined(_AIX)
    if (_gdo_libpath_aix(force_abspath)) {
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




