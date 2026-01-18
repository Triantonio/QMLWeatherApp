#ifndef APIMANAGER_HPP
#define APIMANAGER_HPP

#include <QObject>
#include <QtNetwork>
#include <QtQml>

/**
 * @brief Manages communication with the weather API and exposes data to QML.
 */
class ApiManager : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    // MEMBER
    Q_PROPERTY(int apiRequestGenerated MEMBER m_ApiRequestGenerated NOTIFY
                   updateToApiRequestGenerated)

    // READ
    Q_PROPERTY(bool apiResponseGenerated READ getApiResponseGenerated NOTIFY
                   apiResponseGeneratedChanged)
    Q_PROPERTY(
        QString feelsLikeCValue READ getFeelsLikeCValue NOTIFY jsonFileParsed)
    Q_PROPERTY(QString humidityPercentageValue READ getHumidityValue NOTIFY
                   jsonFileParsed)
    Q_PROPERTY(QString observationTimeValue READ getObservationTimeValue NOTIFY
                   jsonFileParsed)
    Q_PROPERTY(QString precipitationMmValue READ getPrecipitationMmValue NOTIFY
                   jsonFileParsed)
    Q_PROPERTY(
        QString pressureMbValue READ getPressureValue NOTIFY jsonFileParsed)
    Q_PROPERTY(
        QString temperatureCValue READ getTemperatureCValue NOTIFY jsonFileParsed)
    Q_PROPERTY(QString uvIndexValue READ getUvIndexValue NOTIFY jsonFileParsed)
    Q_PROPERTY(QString windDirectionValue READ getWindDirectionValue NOTIFY
                   jsonFileParsed)
    Q_PROPERTY(QString windSpeedKmphValue READ getWindSpeedKmhValue NOTIFY
                   jsonFileParsed)
    Q_PROPERTY(QString weatherDescriptionValue READ getWeatherDescriptionValue
                   NOTIFY jsonFileParsed)
    Q_PROPERTY(QString maxTemperatureCValue READ getMaxTemperatureCValue NOTIFY
                   jsonFileParsed)
    Q_PROPERTY(QString minTemperatureCValue READ getMinTemperatureCValue NOTIFY
                   jsonFileParsed)

    Q_PROPERTY(QStringList weatherValues READ getWeatherValues NOTIFY jsonFileParsed)

public:
    /**
   * @brief Constructs the API manager.
   * @param parent Qt parent object.
   */
    explicit ApiManager(QObject *parent = nullptr);

    /**
   * @brief Builds and sends an HTTP request to the weather API.
   * @param location Location to search for.
   * @param numberOfDays Number of days requested.
   */
    Q_INVOKABLE void generateApiRequest(QString location, int numberOfDays);

    /**
   * @brief Getter for the API response state.
   * @return true when a valid response was received.
   */
    bool getApiResponseGenerated() const;

    /**
   * @brief Setter for the API response state.
   * @param newApiResponseGenerated New state.
   */
    void setApiResponseGenerated(bool newApiResponseGenerated);

    /**
   * @brief Feels-like temperature in °C.
   * @return String value.
   */
    QString getFeelsLikeCValue() const;

    /**
   * @brief Relative humidity value.
   * @return String value.
   */
    QString getHumidityValue() const;

    /**
   * @brief Observation time reported by the API.
   * @return String time value.
   */
    QString getObservationTimeValue() const;

    /**
   * @brief Precipitation in millimeters.
   * @return String value.
   */
    QString getPrecipitationMmValue() const;

    /**
   * @brief Atmospheric pressure in millibars.
   * @return String value.
   */
    QString getPressureValue() const;

    /**
   * @brief Current temperature in °C.
   * @return String value.
   */
    QString getTemperatureCValue() const;

    /**
   * @brief Current UV index.
   * @return String value.
   */
    QString getUvIndexValue() const;

    /**
   * @brief Wind direction.
   * @return String value.
   */
    QString getWindDirectionValue() const;

    /**
   * @brief Wind speed in km/h.
   * @return String value.
   */
    QString getWindSpeedKmhValue() const;

    /**
   * @brief Textual weather description.
   * @return String value.
   */
    QString getWeatherDescriptionValue() const;

    /**
   * @brief Daily maximum temperature in °C.
   * @return String value.
   */
    QString getMaxTemperatureCValue() const;

    /**
   * @brief Daily minimum temperature in °C.
   * @return String value.
   */
    QString getMinTemperatureCValue() const;

    /**
   * @brief List of aggregated weather values.
   * @return List of values.
   */
    QStringList getWeatherValues() const;

signals:
    /**
   * @brief Signal emitted with the generated HTTP request.
   * @param requestCommand Full request URL.
   */
    void requestEmitted(QString requestCommand);

    /**
   * @brief Signal to notify updates to the request counter.
   */
    void updateToApiRequestGenerated();

    /**
   * @brief Signal emitted when the response state changes.
   */
    void apiResponseGeneratedChanged();

    /**
   * @brief Signal emitted when the response JSON is parsed.
   */
    void jsonFileParsed();

public slots:
    /**
   * @brief Slot to update the generated request counter.
   */
    void onUpdateToApiRequestGenerated();

    /**
   * @brief Slot that processes the network reply.
   * @param reply Reply received by QNetworkAccessManager.
   */
    void onNetworkReply(QNetworkReply *reply);

private:
    int m_ApiRequestGenerated = 0;

    bool m_ApiResponseGenerated = false;

    QNetworkAccessManager m_NetworkManager;

    QJsonObject m_JsonObject;

    QString m_FeelsLikeCValue;
    QString m_HumidityValue;
    QString m_ObservationTimeValue;
    QString m_PrecipitationMmValue;
    QString m_PressureValue;
    QString m_TemperatureCValue;
    QString m_UvIndexValue;
    QString m_WindDirectionValue;
    QString m_WindSpeedKmhValue;
    QString m_WeatherDescriptionValue;
    QString m_MaxTemperatureCValue;
    QString m_MinTemperatureCValue;

    QString m_ApiKey;

    /**
   * @brief Prints diagnostic information from the JSON object.
   * @param jsonObject JSON object with the response.
   */
    void printInfo(QJsonObject jsonObject);

    /**
   * @brief Extracts the main weather values from the JSON.
   * @param jsonObject JSON object with the response.
   */
    void getWeatherValues(QJsonObject jsonObject);

    /**
   * @brief Generates a local JSON file with the response.
   * @param jsonDocument JSON document to persist.
   */
    void generateJsonFile(QJsonDocument jsonDocument);

    /**
   * @brief Reads the user settings file.
   */
    void parseUserSettingsJsonFile();

    QVector<QString> m_WeatherValues;
};

#endif // APIMANAGER_HPP
