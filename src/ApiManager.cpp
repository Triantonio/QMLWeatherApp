#include "ApiManager.hpp"

QString const BASEHTTPREQUEST =
    "http://api.worldweatheronline.com/premium/v1/weather.ashx";

QString const USERSETTINGSJSONFILE = "UserSettings.json";

// Example:
// http://api.worldweatheronline.com/premium/v1/weather.ashx?key=xxxxxxxxxxxxx&q=London&fx=no&cc=no&mca=yes&format=xml

ApiManager::ApiManager(QObject *parent) : QObject(parent)
{
  parseUserSettingsJsonFile();

  QObject::connect(this, &ApiManager::updateToApiRequestGenerated, this,
                   &ApiManager::onUpdateToApiRequestGenerated);

  connect(&m_NetworkManager, &QNetworkAccessManager::finished, this,
          &ApiManager::onNetworkReply);
}

void ApiManager::parseUserSettingsJsonFile()
{
  QFile userSettingsJsonFile(USERSETTINGSJSONFILE);

  QString json_string;

  if (userSettingsJsonFile.open(QIODevice::ReadOnly | QIODevice::Text))
  {
    json_string = userSettingsJsonFile.readAll();
    userSettingsJsonFile.close();
  }
  else
    qDebug() << "file not found";

  auto json_doc = QJsonDocument::fromJson(json_string.toUtf8());

  if (!json_doc.isObject())
  {
    qWarning() << "Invalid JSON";
    return;
  }

  QJsonObject jsonObject = json_doc.object();

  m_ApiKey = jsonObject.value("UserApiKey").toString();
}

void ApiManager::generateApiRequest(QString location, int numberOfDays)
{
  QString requestCommand;

  QUrl url(BASEHTTPREQUEST);

  QUrlQuery query;
  query.addQueryItem("key", m_ApiKey);
  query.addQueryItem("q", location);
  query.addQueryItem("num_of_days", QString::number(numberOfDays));
  query.addQueryItem("format", "json");

  url.setQuery(query);
  requestCommand = url.toString();

  QNetworkRequest request(url);
  m_NetworkManager.get(request);

  emit requestEmitted(requestCommand);

  qDebug() << "Request URL:" << requestCommand;
}

void ApiManager::onUpdateToApiRequestGenerated()
{
  qInfo() << "Property updated in ApiManager.cpp";
}

void ApiManager::onNetworkReply(QNetworkReply *reply)
{
  qInfo() << "Response: ";

  if (reply->error() != QNetworkReply::NoError)
  {
    setApiResponseGenerated(false);
    qWarning() << "Network error:" << reply->errorString();
    reply->deleteLater();
    return;
  }

  setApiResponseGenerated(true);

  const QByteArray data = reply->readAll();

  QJsonDocument doc = QJsonDocument::fromJson(data);
  if (!doc.isObject())
  {
    qWarning() << "Invalid JSON";
    reply->deleteLater();
    return;
  }

  QJsonObject jsonObject = doc.object();

  doc.setObject(jsonObject);

  QFile jsonFile("Request.json");
  jsonFile.open(QIODevice::ReadWrite);
  jsonFile.write(doc.toJson());
  jsonFile.close();

  printInfo(jsonObject);
  getWeatherValues(jsonObject);
  m_JsonObject = jsonObject;

  reply->deleteLater();
}

QString ApiManager::getMinTemperatureCValue() const
{
  return m_MinTemperatureCValue;
}

QString ApiManager::getMaxTemperatureCValue() const
{
  return m_MaxTemperatureCValue;
}

QString ApiManager::getWeatherDescriptionValue() const
{
  return m_WeatherDescriptionValue;
}

QString ApiManager::getWindSpeedKmhValue() const { return m_WindSpeedKmhValue; }

QString ApiManager::getWindDirectionValue() const
{
  return m_WindDirectionValue;
}

QString ApiManager::getUvIndexValue() const { return m_UvIndexValue; }

QString ApiManager::getTemperatureCValue() const { return m_TemperatureCValue; }

QString ApiManager::getPressureValue() const { return m_PressureValue; }

QString ApiManager::getPrecipitationMmValue() const
{
  return m_PrecipitationMmValue;
}

QString ApiManager::getObservationTimeValue() const
{
  return m_ObservationTimeValue;
}

QString ApiManager::getHumidityValue() const { return m_HumidityValue; }

QString ApiManager::getFeelsLikeCValue() const { return m_FeelsLikeCValue; }

QStringList ApiManager::getWeatherValues() const
{
    return QStringList(m_WeatherValues.begin(), m_WeatherValues.end());
}

void ApiManager::setApiResponseGenerated(bool newApiResponseGenerated)
{
  if (m_ApiResponseGenerated == newApiResponseGenerated)
    return;
  m_ApiResponseGenerated = newApiResponseGenerated;
  emit apiResponseGeneratedChanged();
}

bool ApiManager::getApiResponseGenerated() const
{
  return m_ApiResponseGenerated;
}

void ApiManager::printInfo(QJsonObject jsonObject)
{
  /// FORMA 1
  QJsonArray monthsArray = jsonObject["data"]
                               .toObject()["ClimateAverages"]
                               .toArray()
                               .at(0)
                               .toObject()["month"]
                               .toArray();

  for (const QJsonValue &monthValue : monthsArray)
  {
    QJsonObject monthObj = monthValue.toObject();

    if (monthObj.value("name").toString() == "July")
    {
      qDebug() << "Avg Min Temp July:"
               << monthObj.value("avgMinTemp").toString();
      break;
    }
  }

  /// FORMA 2
  // data
  QJsonObject dataObj = jsonObject.value("data").toObject();

  // ClimateAverages[0]
  QJsonArray climateArray = dataObj.value("ClimateAverages").toArray();
  QJsonObject climateObj = climateArray.at(0).toObject();

  // month[6] → July
  QJsonArray monthsArray2 = climateObj.value("month").toArray();
  QJsonObject julyObj = monthsArray2.at(6).toObject();

  // absMaxTemp
  QString absMaxTempJuly = julyObj.value("absMaxTemp").toString();

  qDebug() << "Abs Max Temp July:" << absMaxTempJuly;
}

void ApiManager::getWeatherValues(QJsonObject jsonObject)
{
  QJsonObject dataObject = jsonObject.value("data").toObject();

  // current_condition[0]
  QJsonArray currentConditionArray =
      dataObject.value("current_condition").toArray();
  QJsonObject currentConditionObject = currentConditionArray.at(0).toObject();

  m_FeelsLikeCValue = currentConditionObject.value("FeelsLikeC").toString();
  m_HumidityValue = currentConditionObject.value("humidity").toString();
  m_ObservationTimeValue =
      currentConditionObject.value("observation_time").toString();
  m_PrecipitationMmValue = currentConditionObject.value("precipMM").toString();
  m_PressureValue = currentConditionObject.value("pressure").toString();
  m_TemperatureCValue = currentConditionObject.value("temp_C").toString();
  m_UvIndexValue = currentConditionObject.value("uvIndex").toString();
  m_WindDirectionValue =
      currentConditionObject.value("winddir16Point").toString();
  m_WindSpeedKmhValue =
      currentConditionObject.value("windspeedKmph").toString();

  QJsonArray weatherDescriptionArray =
      currentConditionObject.value("weatherDesc").toArray();
  QJsonObject weatherDescriptionObject =
      weatherDescriptionArray.at(0).toObject();
  m_WeatherDescriptionValue =
      weatherDescriptionObject.value("value").toString();

  // weather[0]
  QJsonArray weatherArray = dataObject.value("weather").toArray();
  QJsonObject weatherObject = weatherArray.at(0).toObject();

  m_MaxTemperatureCValue = weatherObject.value("maxtempC").toString();
  m_MinTemperatureCValue = weatherObject.value("mintempC").toString();

  m_WeatherValues = {
      m_FeelsLikeCValue,
      m_TemperatureCValue,
      m_MaxTemperatureCValue,
      m_MinTemperatureCValue,
      m_HumidityValue,
      m_ObservationTimeValue,
      m_PrecipitationMmValue,
      m_PressureValue,
      m_UvIndexValue,
      m_WeatherDescriptionValue,
      m_WindDirectionValue,
      m_WindSpeedKmhValue
  };

  emit jsonFileParsed();
}
