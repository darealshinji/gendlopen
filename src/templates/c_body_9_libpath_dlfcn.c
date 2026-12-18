/* use dlinfo() to get a link map */
GDO_INLINE void _gdo_libpath_dlinfo(bool force_abspath)
{
#ifdef GDO_HAVE_DLINFO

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
            return;
        }
# endif

        if (_gdo_copy_libpath(lm->l_name)) {
            return;
        }
    }

#endif //!GDO_HAVE_DLINFO

#if !defined(GDO_HAVE_DLINFO) || !defined(__linux__)
    GDO_UNUSED(force_abspath);
#endif

    gdo_hndl.libpath[0] = 0;
}


#ifdef GDO_HAVE_DLADDR
GDO_INLINE bool _gdo_call_dladdr(const void *addr)
{
    Dl_info info;

    if (addr && dladdr(addr, &info) != 0 &&
        info.dli_fname &&
        info.dli_fname[0] != 0)
    {
        return _gdo_copy_libpath(info.dli_fname);
    }

    return false;
}
#endif //GDO_HAVE_DLADDR


/* use dladdr() to get the library path from a symbol pointer */
GDO_INLINE void _gdo_libpath_dladdr(void)
{
#ifdef GDO_HAVE_DLADDR // dladdr() (POSIX.1-2024)

    if (gdo_any_symbol_loaded()) {
        if (false
            || _gdo_call_dladdr((void *)GDO_RAWPTR_%%symbol%%)
        ) {
            return;
        }
    }

#endif //!GDO_HAVE_DLADDR

    gdo_hndl.libpath[0] = 0;
}


