#pragma once

class InternalJob
{
public:
	virtual ~InternalJob() {};
	virtual void Excute() = 0;
};
