#ifndef SOCCERFIELDLIB_GLOBAL_H
#define SOCCERFIELDLIB_GLOBAL_H

#include <QtCore/qglobal.h>

/// \brief Import/export macro for SoccerFieldLib shared library symbols.
#if defined(SOCCERFIELDLIB_LIBRARY)
#define SOCCERFIELDLIB_EXPORT Q_DECL_EXPORT
#else
#define SOCCERFIELDLIB_EXPORT Q_DECL_IMPORT
#endif

#endif // SOCCERFIELDLIB_GLOBAL_H
