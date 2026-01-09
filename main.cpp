#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>


using namespace std;

enum class SensorType
{
	Altitude,
	SpeedInKmh,
	FuelConsumption
};

class SensorData
{

	float value;
	SensorType sensorType;
	time_t time;
public:
	SensorType GetSensorType() const { return sensorType; }
	float GetValue() const { return value; }
	void SetValue(float v) { value = v; }
	time_t GetTime() const { return time; }
	SensorData(SensorType sensorType, float value, time_t time)
	{
		this->value = value;
		this->sensorType = sensorType;
		this->time = time;
	}
};


void FillData(vector<SensorData> &v);
time_t CreateTime(int year, int month, int day, int hour, int minute, int second);


int main()
{
	vector<SensorData> sensorData;
	FillData(sensorData);

	//del 1
    time_t startTime = CreateTime(2012, 1, 2, 0, 0, 0);
    time_t endTime =CreateTime(2012, 1, 3, 0, 0, 0);

    int res = count_if (sensorData.begin(), sensorData.end(),
     [&](const SensorData& sd)
     {
        return sd.GetSensorType() == SensorType::Altitude &&
                   sd.GetTime() >= startTime &&
                   sd.GetTime() < endTime;

     });

     cout << "Antal Altitude-registeringar den 2012-01-02:"
        << res << endl;

     // del 2 
     

     bool maxSpeedReached = any_of(sensorData.begin(), sensorData.end(),
	 [](const SensorData& sd)
	 {
		return sd.GetSensorType() == SensorType::SpeedInKmh &&
		sd.GetValue() > 99.9f;
	 });
	 cout <<(maxSpeedReached? "maxhastighet uppnådd "
	                           :"Ingen maxhastighet uppnåd") << endl;
					
		
    

    //   del 3

	for_each(sensorData.begin(), sensorData.end(),
       [] (SensorData& sd)
 {
	if (sd.GetSensorType() == SensorType::FuelConsumption)
 {
	 sd.SetValue(sd.GetValue() * 1.75f);
    }
});

   return 0;
}

void FillData(vector<SensorData>& v)
{
	srand(time(NULL));

	time_t tid = CreateTime(2012, 1, 1, 1, 1, 1 );
	for (int i = 0; i < 100000; i++)
	{
		SensorType type = static_cast<SensorType>(rand() % 3);
		float value = 0.0f;
		if (type == SensorType::Altitude)
			value = rand() % 1000;
		else if (type == SensorType::FuelConsumption)
			value = rand() * 3.0f;
		else if (type == SensorType::SpeedInKmh)
			value = rand() % 110;
		else
		{
			value = 99;
 
		}
	
		v.push_back(SensorData(type,value,tid));
		tid = tid + rand() % 10 + 1;
	}
}

time_t CreateTime(int year, int month, int day, int hour, int minute, int second)
{
	struct tm tid = { 0 };
	tid.tm_year = year-1900;
	tid.tm_mon = month - 1;
	tid.tm_mday = day;
	tid.tm_hour = hour;
	tid.tm_min = minute;
	tid.tm_sec = second;
	return mktime(&tid);
}

