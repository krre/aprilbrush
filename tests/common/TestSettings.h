#include <settings/Settings.h>

class TestSettings : public Settings {

protected:
    void setValue(const QString& key, const QVariant& value) override;
    QVariant value(const QString& key, const QVariant& defaultValue = {}) const override;

private:
    QHash<QString, QVariant> m_settings;
};
