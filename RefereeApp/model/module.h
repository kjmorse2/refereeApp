#ifndef MODULE_H
#define MODULE_H

#include <QObject>

class Module : public QObject
{
    Q_OBJECT
public:
    explicit Module(QObject *parent = nullptr);

public slots: // ** My current plan is that if a user tries to select a module that isn't unlocked yet, we just do nothing. **
    /// \brief when a user selects a module from the view, this slot is called. It will emit a signal to update the view if
    ///     the module is unlocked.
    void moduleSelected();

signals:
    /// \brief emitted from moduleSelected when the user has selected an unlocked module.
    ///     Probably needs contain a reference to the module but don't know what that looks like yet.
    void validModuleSelected();
};

#endif // MODULE_H
