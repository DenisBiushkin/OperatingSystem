#ifndef __CPU_H__
#define __CPU_H__

#include "ArchitectureCPU.h"
#include "Memory.h"
#include "Device.h"
#include "LAN.h"

class CPU 
{
	public:
		CPU(Memory &memory, int MAX_PROCESS, LAN *lan, Device *dev) 
		{
			this->memory = &memory;
			this->lan = lan;
			this->dev = dev;
		}
		~CPU() {}

	// выполнить инструкцию - блок
	Interrupt exeInstr(int addr, SysReg *sysreg) 
	{
		Interrupt interrupt;
		Block* block = fetch(sysreg);
		
		// пустой блок не декодируется
		if (block->getState()) 
			return Error;
		
		// прерывание
		interrupt = decode(block, sysreg);
		
		switch (interrupt)
		{
		case OK:  // изменить PC 

			sysreg->setState(PC, memory->getNextAddr(sysreg->getState(PC)));

			break;
		case Exit: cout << "Exit" << endl;
			return Exit;
		case Dev: // обращение к устройству печати 
			dev->printData(sysreg->getState((Name)block->getNregister()));
			// изменить PC 
			sysreg->setState(PC, memory->getNextAddr(sysreg->getState(PC)));
			break;

			//здесь должна быть суета
		case Lan: {
			// обращение к устройству сети 
			//lan->sendData(sysreg->getState((Name)block->getNregister())); // изменить PC 

			//sysreg->setState(PC, memory->getNextAddr(sysreg->getState(PC)));
			// Логика по Схеме 13:
			int cmd = sysreg->getState(r5); // Смотрим команду в r5
			int regNum = block->getNregister(); // Номер регистра-аргумента (r1, r2...)

			if (cmd == 1) { // P1: Запись в F1
			//	lan->writeF1(sysreg->getState((Name)regNum));
			}
			else if (cmd == 2) { // P2: Чтение из F1
				///sysreg->setState((Name)regNum, lan->readF1());
			}
			else if (cmd == 3) { // P2: Запись в F2
				//lan->writeF2(sysreg->getState((Name)regNum));
			}

			// Сдвигаем PC на следующую команду
			sysreg->setState(PC, memory->getNextAddr(sysreg->getState(PC)));
			break;
		}
			default: 
				return interrupt;
		}

		return OK;
	} // end exelnstr

	void Debug(SysReg *sysreg) 
	{ 
		/* трассировка состояния регистров для одного блока см. Scheduler Debug */
		sysreg->Debug();
		// только один блок
		Block* block = fetch(sysreg);
		block->debugBlock();
		decode(block, sysreg);
		sysreg->Debug();
	}

	private:
		Memory * memory;
		int MAX_PROCESS;
		LAN *lan;
		Device *dev;


		// функции алгоритма CPU
		// выборка инструкции по состоянию PC
		Block* fetch(SysReg *sysreg) 
		{
			return memory->read(sysreg->getState(PC));
		}

	protected:
	virtual Interrupt decode(Block* block, SysReg *sysreg) {
		/* доступ к выборке операнда access: sysreg[id]->getState(....)	*/
		Block* mblock = NULL; /* используется при чтении и записи */
		cout << " opearand " << block->getOperand() << endl;
		switch (block->getCode()) {
		case Mov: /* Перемещение содержимого второго операнда в первый {регистр} */
			sysreg->setState(block->getNregister(), block->getOperand());
			break;
		case Add:
			/* 1. взять содержимое регистра и операнда (тоже регистр) 2. результат записать в первый операнд */
			sysreg->setState((Name)block->getNregister(), sysreg->getState((Name)block->getNregister()) + sysreg->getState((Name)block->getOperand()));
			break;
		case Sub:
			/* 1. взять содержимое регистра и операнда (тоже регистр) 2. результат записать в первый операнд */
			sysreg->setState((Name)block->getNregister(), sysreg->getState((Name)block->getNregister()) - sysreg->getState((Name)block->getOperand()));
			break;
		case Mul:
			/* 1. взять содержимое регистра и операнда (тоже регистр) 2. результат записать в первый операнд */
			sysreg->setState((Name)block->getNregister(), sysreg->getState((Name)block->getNregister())* sysreg->getState((Name)block->getOperand()));
			break;
		case Div:
			if (sysreg->getState((Name)block->getOperand()) == 0) return Div_0;
			/* 1. взять содержимое регистра и операнда (тоже регистр) 2. результат записать в первый операнд */
			sysreg->setState((Name)block->getNregister(), sysreg->getState((Name)block->getNregister()) / sysreg->getState((Name)block->getOperand()));
			break;
		case Int: // прерывание
			return (Interrupt)block->getOperand();
			break;
		case Wmem:
			// Сохранить содержимое регистра в память 
			mblock = memory->read(block->getOperand());
			if (!mblock->getState()) return Error;
			// чтение занятого блока 
			mblock->setOperand(sysreg->getState((Name)block->getNregister()));
			mblock->setState(false); // занят 
			break;
		case Rmem:
			// чтение операнда из блока памяти в регистр 
			mblock = memory->read(block->getOperand());
			if (mblock->getState()) return Empty;
			// чтение только занятого блока 
			sysreg->setState((Name)block->getNregister(), mblock->getOperand());
			break;
		default: return Error;
		}
		return OK;
	} // end decode
};
#endif